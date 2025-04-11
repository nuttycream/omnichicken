#include "motor.h"

#include <stdio.h>

int init_motor_hat(uint16_t frequency) {
    printf("initializing motor hat\n");

    // init pca9865 hat
    // set initial frequency

    return 0;
}

int run_motor(int motor, int speed, int direction) {

    if (motor < 0 || motor > 1) {
        printf("error: invalid: %d, motor can be 0 or 1\n", motor);
        return -1;
    }

    if (speed < 0 || speed > 100) {
        printf("error: invalid %d, speed between 0-100 percent\n", speed);
        return -1;
    }

    // handle motor a
    if (motor == 0) {

        // forward else
        if (direction == 0) {
        } else {
        }
    }
    // handle motor b
    else {

        if (direction == 0) {
        } else {
        }
    }

    return 0;
}

int stop_motor(int motor) {
    if (motor < 0 || motor > 1) {
        printf("error: invalid: %d, motor can be 0 or 1\n", motor);
        return 1;
    }

    return 0;
}

int cleanup_motor() {
    printf("cleaning up motor hat\n");
    return 0;
}
