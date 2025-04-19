#include <stdio.h>
#include <pigpio.h>
#include "init.h"
#include "i2c.h"
#include "pca.h"
#include "motor.h"
#include "motor_encoder.h"

void initialize_all() {
    i2c_init();
    pca9685_init();
    motor_init();

    gpioCfgSetInternals(1 << 10);
    if (gpioInitialise() < 0) {
        fprintf(stderr, "Failed to initialize pigpio.\n");
        exit(1);
    }

    init_motor_encoder_chip(ENC_A_CS);
    init_motor_encoder_chip(ENC_B_CS);
    init_motor_encoder_chip(ENC_C_CS);
}
