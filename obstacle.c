#include "obstacle.h"
#include "constants.h"
#include "gpio.h"
#include "ipc.h"
#include "line.h"
#include "motor.h"
#include "physics.h"
#include "sig.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

volatile int obstacle_detected = 0;

long long start = 0, end = 0, pulse = 0;
float distance = 0;
int timeout_amt = 0;

int setup_obstacle() {

    if (gpio == NULL) {
        fprintf(stderr, "error gpio not setup");
        return -1;
    }

    if (set_gpio_inp(ECHO_PIN) < 0) {
        return -1;
    }
    if (set_gpio_out(TRIG_PIN) < 0) {
        return -1;
    }

    if (clear_gpio(TRIG_PIN) < 0) {
        return -1;
    }

    return 0;
}

void obstacle_tracking() {
    // we track here using
    // vector controls
    // to strafe around the object

    // TODO:
    // refactor out detect_obstacle
    // ensure that just sets obstacle_detected
    // continuously
    // create a separate function
    // for getting the distance
    // keep track of the distance
    // compare it here
    // if the distance +- 1 from the safe distance
    // move towards it
    // ensure it remains within that distance
    // as it strafes

    // NEW IDEA
    // dont care about obstacle sensors after here
    // we just move around the object in a FIXED half
    // circle

    // FOR EVERYTHING THAT IS HOLY
    // I SUMMON THEE ARTY FISHY CLAUDEY
    // PLEASE HELP AN OBSTACLE TRACKING
    // CIRCLE TRAJECTORY FOR WHICH
    // WE CAN USE !!!
    // needs to be double checked
    // confirmed
    // and tested

    // radius of circular path in cm
    float radius = 100;
    // radians per econd, positive for counter clockwise
    float angular_speed = -1.5;

// rpm of motors
#define MAX_RPM 130

    printf("obstacle track deez.....\n");

    time_t start_time = time(NULL);
    time_t curr_time;
    // max time in tracking mode
    int timeout_secs = 30;

    while (keep_running) {
        // For circular motion while facing the obstacle:
        // 1. No radial movement (vx = 0)
        // 2. Tangential movement (vy = radius * angular_speed)
        // 3. Rotate to keep facing the center (omega = angular_speed)
        float vx = 0;
        float vy = radius * angular_speed;
        float omega = angular_speed;

        // Compute wheel speeds using inverse kinematics
        double v1, v2, v3;
        //compute_ik(vx, vy, omega, &v1, &v2, &v3);
        compute_ik(4, 0, 0, &v1, &v2, &v3);

        // Convert angular velocities to motor speeds (0-100%)
        int speed1 = (fabs(v1) / (2 * PI) * 60 * 100 / MAX_RPM);
        int speed2 = (fabs(v2) / (2 * PI) * 60 * 100 / MAX_RPM);
        int speed3 = (fabs(v3) / (2 * PI) * 60 * 100 / MAX_RPM);

        // Clamp speeds to valid range
        speed1 = (speed1 > 100) ? 100 : (speed1 < 0) ? 0 : speed1;
        speed2 = (speed2 > 100) ? 100 : (speed2 < 0) ? 0 : speed2;
        speed3 = (speed3 > 100) ? 100 : (speed3 < 0) ? 0 : speed3;

        // Set motor directions based on the sign of velocity
        int dir1 = (v1 >= 0) ? FORWARD : BACKWARD;
        int dir2 = (v2 >= 0) ? BACKWARD : FORWARD;
        int dir3 = (v3 >= 0) ? FORWARD : BACKWARD;

        printf("speed 1: %d dir 1: %d\nspeed 2: %d dir 2: %d\nspeed 3: %d dir "
               "3: %d\n",
               speed1, dir1, speed2, dir2, speed3, dir3);

        // Run motors
        run_motor(MOTORA, MAX_SPEED, dir1);
        run_motor(MOTORB, MAX_SPEED, dir2);
        run_motor(MOTORC, MAX_SPEED, dir3);

        // Sleep briefly to prevent CPU overuse
        usleep(10000); // 10 ms

        // Check for line detection (to return to line following)
        // When go_left and go_right are both 0, robot is centered on the line
        // NOPE NOT GONNA USE THIS
        // SETUP FOR EDGE LINE DETECTION
        /*
        if (go_left == 0 && go_right == 0) {
            // Verify we actually have line sensors detecting something
            // Using the "sensors" array from the shared memory
            // Check if any line sensor detects a line
            int line_detected = 0;
            for (int i = 0; i < NUM_LINE_SENSORS; i++) {
                if (get_gpio(four_sensors[i]) == 1) {
                    line_detected = 1;
                    break;
                }
            }

            if (line_detected) {
                printf("Line detected, exiting obstacle tracking\n");
                break;
            }
        } 
        */

        curr_time = time(NULL);
        // detect edge sensors
        // return from obstacle mode
        /*
        if (curr_time - start_time > 2 && edge_left == 1) {
            run_motor(MOTORA, MAX_SPEED, BACKWARD);
            run_motor(MOTORB, MAX_SPEED, FORWARD);
            run_motor(MOTORC, MAX_SPEED, BACKWARD);
            printf("edge detect left exiting\n");
            break;
        } else if (curr_time - start_time > 2 && edge_right == 1) {
            run_motor(MOTORA, MAX_SPEED, FORWARD);
            run_motor(MOTORB, MAX_SPEED, BACKWARD);
            run_motor(MOTORC, MAX_SPEED, FORWARD);
            printf("edge detect right exiting\n");
            break;
        }
        */

        // Safety check: if obstacle is no longer detected
        /*
        if (curr_time - start_time > 5 && obstacle_detected == 0) {
            printf("obstacle no longer detected exiting obstacle tracking\n");
            break;
        }
        */

        // Safety timeout
        if (curr_time - start_time > timeout_secs) {
            printf("timeout reached for obstacle tracking\n");
            break;
        }
    }

    stop_motor(MOTORA);
    stop_motor(MOTORB);
    stop_motor(MOTORC);

    printf("exiting obstacle tracking mode\n");
}

void obstacle_avoidance() {
    // keep rotating and checking using side
    // mounted obstacle sensors
    // to go right
    while (keep_running) {

        // rotate for now until no obstacle detected

        // should reach here
        // when no obstacle is detected
        // then continue along the main loop
        return;
    }
}

// this runs asynchronously
// only to detect the obstacle the first time
// after it detects it the first time it
// switches to obstacle
// tracking/avoidance mode
void *detect_obstacle(void *args) {

    Shared *shared = args;

    while (keep_running) {
        if (clear_gpio(TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to clear trig pin initial\n");
            return NULL;
        }

        // TODO: must not hardcode
        usleep(2);

        if (toggle_gpio(1, TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to send trig pulse\n");
            return NULL;
        }

        usleep(TRIGGER_RATE);

        if (clear_gpio(TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to clear trig pin after pulse\n");
            return NULL;
        }

        timeout_amt = 0;

        while (!(get_gpio(ECHO_PIN)) && timeout_amt < 30000) {
            timeout_amt++;
            usleep(1);
        }

        // return -1 for now since we need to continue
        // from the main while loop?
        if (timeout_amt >= 30000) {
            fprintf(stderr, "error: timedout waiting for echo pulse start\n");
            usleep(60000);
            continue;
        }

        start = get_microseconds();

        timeout_amt = 0;

        while (get_gpio(ECHO_PIN) && timeout_amt < 30000) {
            timeout_amt++;
            usleep(1);
        }

        if (timeout_amt >= 30000) {
            fprintf(stderr, "error: timedout waiting for echo pulse end\n");
            usleep(60000);
            continue;
        }

        end = get_microseconds();

        pulse = end - start;
        distance = get_cm(pulse);

        // SET VOLTATILE POINTER HERE
        if (distance <= SAFE_DISTANCE_CM) {
            obstacle_detected = 1;
            shared->obstacle = 1;
        } else {
            obstacle_detected = 0;
            shared->obstacle = 0;
        }
    }

    return NULL;
}

long long get_microseconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ts.tv_sec * 1000000LL) + (ts.tv_nsec / 1000);
}

float get_cm(long long pulse) { return (pulse * 0.034) / 2.0; }
