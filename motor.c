#include "motor.h"
#include "gpio.h"
#include "pca.h"

#include <stdio.h>

int init_motor_hat(uint16_t frequency) {
    printf("initializing motor hat\n");

    // ok it seems i think since we set up
    // each i2c address up individually
    // we have to specifiy by switching
    // address bus then doing what we need
    // to do for that motorhat
    // hopefully this is 'fast' enough
    // but it should be

    PCA9685_Init(MOTORHAT_1);
    PCA9685_SetPWMFreq(frequency);

    PCA9685_Init(MOTORHAT_2);
    PCA9685_SetPWMFreq(frequency);

    return 0;
}

int run_motor(int motor, int speed, int direction) {
    if (motor < 0 || motor > 2) {
        printf("error: invalid: %d, motor can be 0 or 1 or 2\n", motor);
        return -1;
    }

    if (speed < 0 || speed > 100) {
        printf("error: invalid %d, speed between 0-100 percent\n", speed);
        return -1;
    }

    if (direction < 0 || direction > 1) {
        printf("error: invalid %d direction dawg must be between 0-1\n",
               direction);
        return -1;
    }

    // handle motora & b on motorhat1
    if (motor == 0 || motor == 1) {
        if (setup_i2c(MOTORHAT_1) < 0) {
            printf("error: failed to switch motorhat 0x%x\n", MOTORHAT_1);
            return -1;
        }

        // motor a
        if (motor == 0) {
            PCA9685_SetPwmDutyCycle(PWMA, speed);
            if (direction == 0) {
                PCA9685_SetLevel(AIN1, 0);
                PCA9685_SetLevel(AIN2, 1);
            } else {
                PCA9685_SetLevel(AIN1, 1);
                PCA9685_SetLevel(AIN2, 0);
            }
        }
        // motor b
        else if (motor == 1) {
            PCA9685_SetPwmDutyCycle(PWMB, speed);
            if (direction == 0) {
                PCA9685_SetLevel(BIN1, 0);
                PCA9685_SetLevel(BIN2, 1);
            } else {
                PCA9685_SetLevel(BIN1, 1);
                PCA9685_SetLevel(BIN2, 0);
            }
        }
    }
    // handle motorc should be connected to ma1 on motohat2
    else if (motor == 2) {
        if (setup_i2c(MOTORHAT_2) < 0) {
            printf("error: failed to switch motorhat 0x%x\n", MOTORHAT_2);
            return -1;
        }

        PCA9685_SetPwmDutyCycle(PWMA, speed);
        if (direction == 0) {
            PCA9685_SetLevel(AIN1, 0);
            PCA9685_SetLevel(AIN2, 1);
        } else {
            PCA9685_SetLevel(AIN1, 1);
            PCA9685_SetLevel(AIN2, 0);
        }
    }

    terminate_i2c();

    return 0;
}

int stop_motor(int motor) {
    if (motor < 0 || motor > 2) {
        printf("error: invalid: %d, motor can be 0, 1, or 2\n", motor);
        return -1;
    }

    // handle explicit switch
    if (motor < 2) {
        if (setup_i2c(MOTORHAT_1) < 0) {
            printf("error: failed to switch motorhat 0x%x\n", MOTORHAT_1);
            return -1;
        }
    } else {
        if (setup_i2c(MOTORHAT_2) < 0) {
            printf("error: failed to switch motorhat 0x%x\n", MOTORHAT_2);
            return -1;
        }
    }

    if (motor == 0 || motor == 2) {
        PCA9685_SetPwmDutyCycle(PWMA, 0);
    } else if (motor == 1) {
        PCA9685_SetPwmDutyCycle(PWMB, 0);
    }

    terminate_i2c();

    return 0;
}

int cleanup_motor() {
    printf("cleaning up motor hat\n");

    setup_i2c(MOTORHAT_1);
    terminate_i2c();

    setup_i2c(MOTORHAT_2);
    terminate_i2c();

    return 0;
}
