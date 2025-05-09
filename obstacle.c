#include "obstacle.h"
#include "constants.h"
#include "gpio.h"
#include "ipc.h"
#include "motor.h"
#include "physics.h"
#include "sig.h"

#include <stdio.h>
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
    while (keep_running) {
    }
}

void obstacle_avoidance() {
    // keep rotating and checking using side
    // mounted obstacle sensors
    // to go right
    while (keep_running) {

        // rotate for now until no obstacle detected
        if (obstacle_detected == 1) {
            run_motor(MOTORA, MAX_SPEED, BACKWARD);
            run_motor(MOTORB, MAX_SPEED, FORWARD);
            run_motor(MOTORC, MAX_SPEED, BACKWARD);
            continue;
        }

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
