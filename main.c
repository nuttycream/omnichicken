#include "gpio.h"
#include "motor.h"
#include "motor_encoder.h"
#include "pigpio.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MOTORA 0
#define MOTORB 1
#define MOTORC 2

#define MOTORHAT1 0x40
#define MOTORHAT2 0x50

#define PWM_FREQ 100
#define FORWARD 0
#define BACKWARD 1

// rate of acceleration/deacceleration
// in ms
// 200ms default
#define RATE 200000

static volatile sig_atomic_t keep_running = 1;

static void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

int main(int argc, char *argv[]) {

    if (signal(SIGINT, sig_handler) == SIG_ERR) {
        fprintf(stderr, "gpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (setup_gpio(1) < 0) {
        fprintf(stderr, "gpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (init_motor_hat(PWM_FREQ < 0)) {
        fprintf(stderr, "motorhats initialization failed.\n");
        return EXIT_FAILURE;
    }

    int ret = init_motor_encoder_chip(SPI0_CE0);
    ret += init_motor_encoder_chip(SPI0_CE1);
    if (ret != 0) {
        fprintf(stderr, "err initializing the LS7336R chip.\n");
        return EXIT_FAILURE;
    }

    while (keep_running) {
        printf("max speed\n");
        if (run_motor(MOTORA, 100, FORWARD) != 0) {
            printf("error: failed to run_motor a to 100\n");
            keep_running = 0;
            break;
        }
        if (run_motor(MOTORB, 100, FORWARD) != 0) {
            printf("error: failed to run_motor b to 100\n");
            keep_running = 0;
            break;
        }
        if (run_motor(MOTORC, 100, FORWARD) != 0) {
            printf("error: failed to run_motor c to 100\n");
            keep_running = 0;
            break;
        }
        sleep(4);

        // slow down to 15% GRADUALLY
        for (int i = 100; i > 15; i--) {
            printf("curr_speed:%d\n", i);
            if (run_motor(MOTORA, i, FORWARD) != 0) {
                printf("error: failed to run_motor to %d\n", i);
                keep_running = 0;
                break;
            }
            if (run_motor(MOTORB, i, FORWARD) != 0) {
                printf("error: failed to run_motor to %d\n", i);
                keep_running = 0;
                break;
            }
            if (run_motor(MOTORC, i, FORWARD) != 0) {
                printf("error: failed to run_motor to %d\n", i);
                keep_running = 0;
                break;
            }
            // this is the rate we will GRADUALLY
            // decrease with
            usleep(RATE);
        }

        printf("stopping\n");
        stop_motor(MOTORB);
        stop_motor(MOTORA);
        stop_motor(MOTORC);
    }

    // not gonna handle these errors for now
    // they should just continue to stop the others
    stop_motor(MOTORB);
    stop_motor(MOTORC);
    stop_motor(MOTORA);

    bbSPIClose(SPI0_CE0);
    bbSPIClose(SPI0_CE1);
    gpioTerminate();

    if (cleanup_motor() != 0) {
        printf("error: failed to cleanup motor\n");
        return EXIT_FAILURE;
    }

    if (terminate_gpio() != 0) {
        printf("error: failed to terminate io\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
