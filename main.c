#include "constants.h"
#include "gpio.h"
#include "ipc.h"
#include "line.h"
#include "motor.h"
#include "motor_encoder.h"
#include "obstacle.h"
#include "pigpio.h"
#include "rgb.h"
#include "sig.h"
#include "term.h"
#include "wander.h"

#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int shared_fd = -1;

// utility func for cleanup
// instead of returning
// just crash the program
// if it fails
void cleanup_everything();

int main(int argc, char *argv[]) {

    printf("Setting up GPIO DRA\n");
    if (setup_gpio() < 0) {
        fprintf(stderr, "gpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    printf("Setting up pigpio\n");
    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    printf("Setting up motor hat\n");
    if (init_motor_hat(PWM_FREQ) < 0) {
        fprintf(stderr, "motorhats initialization failed.\n");
        return EXIT_FAILURE;
    }

    printf("Setting up obstacle sensor\n");
    if (setup_obstacle() < 0) {
        fprintf(stderr, "error: failed to init obstacle sensors\n");
        return EXIT_FAILURE;
    }

    printf("Setting up line sensors\n");
    if (setup_line_sensors() < 0) {
        fprintf(stderr, "error: failed to init line sensors\n");
        return EXIT_FAILURE;
    }

    printf("Setting up edge sensors\n");
    if (setup_edge_sensors() < 0) {
        fprintf(stderr, "error: failed to init edge sensors\n");
        return EXIT_FAILURE;
    }
    printf("Setting up C-c signal handler\n");
    setup_sig_handle();

    // this takes time to spool up
    // so we can setup sighandle before
    printf("Setting up motor encoder: %d\n", SPI0_CE0);
    int ret = init_motor_encoder_chip(SPI0_CE0);

    printf("Setting up motor encoder: %d\n", SPI0_CE1);
    ret += init_motor_encoder_chip(SPI0_CE1);
    if (ret != 0) {
        fprintf(stderr, "err initializing the LS7336R chip.\n");
        return EXIT_FAILURE;
    }

    printf("Setting up termios\n");
    set_conio_terminal_mode();

    // shared mem object for omniscient
    // TODO: instead of using volatile ints
    // lets see if we can pass this around?
    Shared shared = {
        .ver = 0,
        .direction = -1,
        .motor_power = {0, 0, 0},
        .obstacle = -1,
        .go_left = -1,
        .go_right = -1,
        .sensors = {0, 0, 0, 0},
        .sensor_mode = 1,
        .bot_mode = 0,
        .obstacle_mode = OBSTACLE_TRACKING_MODE,
        .allow_rgb = 2,
    };

    shared_fd = create_shared(&shared);

    // ----- THREADS
    pthread_t threads[THREAD_CNT];

    // ----- Obstacle Detection
    printf("Creating thread for obstacle detection\n");
    if (pthread_create(&threads[0], NULL, detect_obstacle, &shared) != 0) {
        fprintf(stderr, "error: failed to create obstacle detection thread\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    // ------ Line Detection
    printf("Creating thread for line detection\n");
    if (pthread_create(&threads[1], NULL, detect_line, &shared) != 0) {
        fprintf(stderr, "error: failed to create line detection thread\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    // ------ Edge Detection
    printf("Creating thread for edge linedetection\n");
    if (pthread_create(&threads[2], NULL, detect_edge, &shared) != 0) {
        fprintf(stderr, "error: failed to create edge detection thread\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    // ------ RGB Detection
    printf("Creating thread for rgb detection (unused)\n");
    if (pthread_create(&threads[3], NULL, detect_rgb, &shared) != 0) {
        fprintf(stderr, "error: failed to create rgb detection thread\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    // ----- MANUAL CONTROL SHOULD BE LAST THREAD
    // NOTE: while we can always keep this on
    printf("Creating thread for manual inputs\n");
    if (pthread_create(&threads[THREAD_CNT - 1], NULL, listen_input, &shared) !=
        0) {
        fprintf(stderr, "error: failed to create manual ctrl thread\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    printf("\n");
    printf("================================\n");
    printf("To toggle bot mode press 'r/R'\n");
    printf("To toggle sensor mode press 't/T'\n");
    printf("To switch obstacle mode press 'z/Z'\n");
    printf("To toggle rgb detection press 'y/Y'\n");
    printf("================================\n");
    printf("Press button to start...\n");
    printf("\n");

    if (set_gpio_inp(BUTTON_PIN) < 0) {
        printf("error: failed to set button input\n");
        cleanup_everything();
        return EXIT_FAILURE;
    }

    int button_pressed = 0;
    while (keep_running) {
        /*
        int button_status = get_gpio(BUTTON_PIN);
        if (button_status == 1 && button_pressed == 0) {
            printf("Button Pressed... Starting...\n");
            button_pressed = 1;
        } else if (button_pressed == 0) {
            continue;
        }
        */

        if (shared.bot_mode == MANUAL_CTRL_MODE) {
            if (shared.direction == FORWARD) {
                run_motor(MOTORA, MAX_SPEED, FORWARD);
                run_motor(MOTORB, MAX_SPEED, FORWARD);
                stop_motor(MOTORC);

            } else if (shared.direction == BACKWARD) {
                run_motor(MOTORA, MAX_SPEED, BACKWARD);
                run_motor(MOTORB, MAX_SPEED, BACKWARD);
                stop_motor(MOTORC);

            } else if (shared.direction == ROTATE_LEFT) {
                run_motor(MOTORA, MAX_SPEED, BACKWARD);
                run_motor(MOTORB, MAX_SPEED, FORWARD);
                run_motor(MOTORC, MAX_SPEED, BACKWARD);

            } else if (shared.direction == ROTATE_RIGHT) {
                run_motor(MOTORA, MAX_SPEED, FORWARD);
                run_motor(MOTORB, MAX_SPEED, BACKWARD);
                run_motor(MOTORC, MAX_SPEED, FORWARD);

            } else if (shared.direction == -1) {
                stop_motor(MOTORA);
                stop_motor(MOTORB);
                stop_motor(MOTORC);
            }

        } else if (shared.bot_mode == LINE_FOLLOWING_MODE) {

            if (obstacle_detected == 1) {

                if (shared.obstacle_mode == OBSTACLE_AVOIDANCE_MODE) {
                    run_motor(MOTORA, MAX_SPEED, BACKWARD);
                    run_motor(MOTORB, MAX_SPEED, FORWARD);
                    run_motor(MOTORC, MAX_SPEED, BACKWARD);

                    continue;

                } else if (shared.obstacle_mode == OBSTACLE_TRACKING_MODE) {
                    // pause
                    stop_motor(MOTORA);
                    stop_motor(MOTORB);
                    stop_motor(MOTORC);

                    // enter confirmation loop
                    // this will break once the
                    // timer reaches 2 seconds
                    // this is to confirm whether or
                    // not an obstacle is truly there
                    int timer = 0;
                    while (timer < 2) {
                        if (obstacle_detected == 0) {
                            break;
                        } else {
                            timer++;
                        }
                        sleep(1);
                    }

                    if (timer == 2) {
                        // note
                        // this will keep running as we are
                        // in obstacle mode
                        // until the edge sensors
                        // re pick up the line

                        // high level overview
                        // keep distance within margin of error +-1
                        // strafe/avoid
                        // SAFE_DISTANCE_CM
                        obstacle_tracking();
                    }
                }
            }

            // handle color detection before the line
            // detection logic
            if (shared.allow_rgb == 1 && found_line == 0) {
                // if red then stop, this will continue
                // to stop unless we stop the program.
                // otherwise do whatever
                // should we add a delay to confirm?
                // similar to object detection
                //
                if (check_color() == RED) {
                    stop_motor(MOTORA);
                    stop_motor(MOTORB);
                    stop_motor(MOTORC);
                    cleanup_everything();
                    return EXIT_SUCCESS;
                }

                if (check_color() == GREEN) {
                    printf("FOUND GREEN\n");
                    while (keep_running) {
                        run_motor(MOTORA, MAX_SPEED / 2, BACKWARD);
                        run_motor(MOTORB, MAX_SPEED / 2, FORWARD);
                        run_motor(MOTORC, MAX_SPEED / 2, BACKWARD);
                        sleep(5);
                        if (found_line == 1) {
                            continue;
                        }
                    }
                }
            }

            // handle CORRECTING FOR LOST LINE ON LEFT
            if (go_left == 1 && go_right == 0) {
                stop_motor(MOTORA);
                run_motor(MOTORB, MAX_SPEED, FORWARD);
                run_motor(MOTORC, MAX_SPEED, BACKWARD);
            }
            // handle correcting FOR LOST LINE
            else if (go_right == 1 && go_left == 0) {
                run_motor(MOTORA, MAX_SPEED, FORWARD);
                stop_motor(MOTORB);
                run_motor(MOTORC, MAX_SPEED, FORWARD);
            }
            // otherwise go forward
            else if (go_right == 0 && go_left == 0) {
                run_motor(MOTORA, MAX_SPEED, FORWARD);
                run_motor(MOTORB, MAX_SPEED, FORWARD);
                stop_motor(MOTORC);
            }
        } else if (shared.bot_mode == WANDER_MODE) {
            wander_mode();
        }

        // dont handle failure for now
        // just continue and have the func
        // fprintf
        update_shared(shared_fd, &shared);

        usleep(RATE);
    }

    for (int i = 0; i < THREAD_CNT; i++) {
        pthread_join(threads[i], NULL);
    }

    cleanup_everything();

    return EXIT_SUCCESS;
}

void cleanup_everything() {
    int res = 0;
    res += stop_motor(MOTORB);
    res += stop_motor(MOTORC);
    res += stop_motor(MOTORA);
    if (res != 0) {
        fprintf(stderr, "error: failed to stop motors\n");
    }

    // motor encoders
    res = 0;
    res += bbSPIClose(SPI0_CE0);
    res += bbSPIClose(SPI0_CE1);
    if (res != 0) {
        fprintf(stderr, "error: failed to close SPI\n");
    }

    gpioTerminate();

    if (cleanup_motor() != 0) {
        fprintf(stderr, "error: failed to cleanup motor\n");
        exit(-1);
    }

    if (terminate_gpio() != 0) {
        fprintf(stderr, "error: failed to terminate io\n");
        exit(-1);
    }

    if (terminate_shared(shared_fd) < 0) {
        fprintf(stderr, "error: failed to terminate shared mem\n");
        exit(-1);
    }
}
