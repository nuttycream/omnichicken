#include "wander.h"
#include "constants.h"
#include "motor.h"
#include "obstacle.h"
#include "sig.h"
#include "unistd.h"

#include <stdlib.h>
#include <time.h>

// internal stuff
int init = 0;
int time_remaining = 0;
int state = CHICKEN_FORWARD;

// utility func to seed the rng
void init_wander_mode() {
    srand(time(NULL));

    state = CHICKEN_FORWARD;
    // 2 - 6 seconds
    time_remaining = (rand() % 5) + 2;
    init = 1;
}

void wander_mode() {

    if (!init) {
        init_wander_mode();
    }

    if (obstacle_detected || !keep_running) {
        stop_motor(MOTORA);
        stop_motor(MOTORB);
        stop_motor(MOTORC);
        return;
    }

    if (time_remaining > 0) {
        time_remaining--;
    }

    // I SUMMON THEE GOD OF
    // LAZYNESS AND LORD OF ALL
    // CODE RIPPING SON OF A GUN
    // Arty Fishy CLAUDE SONNET 3.7!!!!

    switch (state) {
        case CHICKEN_FORWARD:
            run_motor(MOTORA, MAX_SPEED, FORWARD);
            run_motor(MOTORB, MAX_SPEED, FORWARD);
            stop_motor(MOTORC);

            if (time_remaining <= 0) {
                state = (rand() % 2) + 1;

                if (state == CHICKEN_ROTATE) {
                    time_remaining = (rand() % 3) + 1;

                    int rotate_direction =
                        (rand() % 2) ? ROTATE_LEFT : ROTATE_RIGHT;

                    if (rotate_direction == ROTATE_LEFT) {
                        printf("chickening left for %d seconds\n",
                               time_remaining);
                    } else {
                        printf("chickening right for %d seconds\n",
                               time_remaining);
                    }

                    if (rotate_direction == ROTATE_LEFT) {
                        run_motor(MOTORA, MAX_SPEED, BACKWARD);
                        run_motor(MOTORB, MAX_SPEED, FORWARD);
                        run_motor(MOTORC, MAX_SPEED, BACKWARD);
                    } else {
                        run_motor(MOTORA, MAX_SPEED, FORWARD);
                        run_motor(MOTORB, MAX_SPEED, BACKWARD);
                        run_motor(MOTORC, MAX_SPEED, FORWARD);
                    }
                } else {
                    time_remaining = (rand() % 5) + 2;
                    printf("stopping for %d s\n", time_remaining);

                    stop_motor(MOTORA);
                    stop_motor(MOTORB);
                    stop_motor(MOTORC);
                }
            }
            sleep(1);
            break;

        case CHICKEN_ROTATE:
            if (time_remaining <= 0) {
                state = CHICKEN_FORWARD;
                time_remaining = (rand() % 5) + 2;
                printf("wandering forward for %d s\n", time_remaining);
            }
            sleep(1);
            break;

        case CHICKEN_STOP:
            if (time_remaining <= 0) {
                state = CHICKEN_FORWARD;
                time_remaining = (rand() % 5) + 2;
                printf("wandering forward for %d s\n", time_remaining);
            }
            sleep(1);
            break;
    }
}
