#include "gpio.h"
#include "ipc.h"
#include "motor.h"
#include "motor_encoder.h"
#include "obstacle.h"
#include "pigpio.h"
#include "sig.h"

#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#define MOTORA 0
#define MOTORB 1
#define MOTORC 2

#define PWM_FREQ 100
#define FORWARD 0
#define BACKWARD 1
#define ROTATE_LEFT 2
#define ROTATE_RIGHT 3

#define MAX_SPEED 100
#define MIN_SPEED 0

// rate of acceleration/de-acceleration
// 100ms default
#define RATE 100000

// preprocessor macro to allow for
// wasd controls
// todo: move this to its own term.h
#define ALLOW_MAN_CTRL 1

#if ALLOW_MAN_CTRL
static struct termios orig_termios;

void reset_terminal_mode() { tcsetattr(0, TCSANOW, &orig_termios); }

void set_conio_terminal_mode() {
    struct termios new_termios;
    tcgetattr(0, &orig_termios);
    new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO_PIN);
    tcsetattr(0, TCSANOW, &new_termios);
    atexit(reset_terminal_mode);
}

int kbhit() {
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv);
}

int getch() {
    int r;
    unsigned char c;
    if ((r = read(0, &c, sizeof(c))) < 0)
        return r;
    else
        return c;
}
#endif

int main(int argc, char *argv[]) {

    if (detect_peripheral_base() < 0) {
        fprintf(stderr, "error: somehow couldn't detect gpio addr\n");
        printf("defaulting to 0x%x\n", current_peri_base);
    }

    if (setup_gpio() < 0) {
        fprintf(stderr, "gpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (init_motor_hat(PWM_FREQ) < 0) {
        fprintf(stderr, "motorhats initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (setup_obstacle() < 0) {
        fprintf(stderr, "error: failed to init obstacle sensors\n");
        return EXIT_FAILURE;
    }

    setup_sig_handle();

    int ret = init_motor_encoder_chip(SPI0_CE0);
    ret += init_motor_encoder_chip(SPI0_CE1);
    if (ret != 0) {
        fprintf(stderr, "err initializing the LS7336R chip.\n");
        return EXIT_FAILURE;
    }

#if ALLOW_MAN_CTRL
    printf("Use W-forward S-backward, Q/E to strafe, X to stop. CTRL+C to "
           "exit.\n");
    set_conio_terminal_mode();
#endif

    // shared mem object for omniscient
    Shared shared = {.ver = 0, .direction = -1, .motor_power = {0, 0, 0}};
    int shared_fd = create_shared(&shared);

    // lets handle threads here
    pthread_t threads[1];

    for (int i = 0; i < 1; i++) {
        int res = pthread_create(&threads[i], NULL, detect_obstacle, NULL);
        if (res != 0) {
            fprintf(stderr, "error: failed to create thread\n");
            // TODO: more terminations here
            terminate_gpio();
            terminate_i2c();
            cleanup_motor();
            return EXIT_FAILURE;
        }
    }

    while (keep_running) {

#if ALLOW_MAN_CTRL
        if (kbhit()) {
            char ch = getch();
            switch (ch) {
            case 'w':
                shared.direction = FORWARD;
                break;
            case 's':
                shared.direction = BACKWARD;
                break;
            case 'e':
                shared.direction = ROTATE_LEFT;
                break;
            case 'q':
                shared.direction = ROTATE_RIGHT;
                break;
            case 'x':
                shared.direction = -1;
                stop_motor(MOTORA);
                stop_motor(MOTORB);
                stop_motor(MOTORC);

                shared.motor_power[0] = 0;
                shared.motor_power[1] = 0;
                shared.motor_power[2] = 0;

                continue;
            }
        }
#endif

        if (obstacle_detected == 1) {
            stop_motor(MOTORA);
            stop_motor(MOTORB);
            stop_motor(MOTORC);

            shared.obstacle = 1;

            shared.motor_power[0] = 0;
            shared.motor_power[1] = 0;
            shared.motor_power[2] = 0;

            continue;
        } else {
            shared.obstacle = 0;
        }

        if (shared.direction == FORWARD) {
            run_motor(MOTORA, MAX_SPEED, FORWARD);
            run_motor(MOTORB, MAX_SPEED, FORWARD);
            run_motor(MOTORC, MAX_SPEED, FORWARD);

            // LOL
            shared.motor_power[0] = 100;
            shared.motor_power[1] = 100;
            shared.motor_power[2] = 100;
        } else if (shared.direction == BACKWARD) {
            run_motor(MOTORA, MAX_SPEED, BACKWARD);
            run_motor(MOTORB, MAX_SPEED, BACKWARD);
            run_motor(MOTORC, MAX_SPEED, BACKWARD);

            shared.motor_power[0] = -100;
            shared.motor_power[1] = -100;
            shared.motor_power[2] = -100;
        } else if (shared.direction == ROTATE_LEFT) {
            run_motor(MOTORA, MAX_SPEED, BACKWARD);
            run_motor(MOTORB, MAX_SPEED, FORWARD);
            run_motor(MOTORC, MAX_SPEED, BACKWARD);

            shared.motor_power[0] = -100;
            shared.motor_power[1] = 100;
            shared.motor_power[2] = -100;
        } else if (shared.direction == ROTATE_RIGHT) {
            run_motor(MOTORA, MAX_SPEED, FORWARD);
            run_motor(MOTORB, MAX_SPEED, BACKWARD);
            run_motor(MOTORC, MAX_SPEED, FORWARD);

            shared.motor_power[0] = 100;
            shared.motor_power[1] = -100;
            shared.motor_power[2] = 100;
        }

        // dont handle failure for now
        // just continue and have the func
        // fprintf
        update_shared(shared_fd, &shared);

        usleep(RATE);
    }

    // not gonna handle these errors for now
    // they should just continue to stop the others
    stop_motor(MOTORB);
    stop_motor(MOTORC);
    stop_motor(MOTORA);

    // motor encoders
    bbSPIClose(SPI0_CE0);
    bbSPIClose(SPI0_CE1);

    gpioTerminate();

    for (int i = 0; i < 1; i++) {
        pthread_join(threads[i], NULL);
    }

    if (cleanup_motor() != 0) {
        fprintf(stderr, "error: failed to cleanup motor\n");
        return EXIT_FAILURE;
    }

    if (terminate_gpio() != 0) {
        fprintf(stderr, "error: failed to terminate io\n");
        return EXIT_FAILURE;
    }

    if (terminate_shared(shared_fd) < 0) {
        fprintf(stderr, "error: failed to terminate shared mem\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
