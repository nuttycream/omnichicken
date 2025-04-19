#include "gpio.h"
#include "motor.h"
#include "motor_encoder.h"
#include "pigpio.h"
#include "terminal_control.h"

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

static volatile sig_atomic_t keep_running = 1;

static void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

int main(int argc, char *argv[]) {

    if (signal(SIGINT, sig_handler) == SIG_ERR) {
        fprintf(stderr, "Failed to register SIGINT handler.\n");
        return EXIT_FAILURE;
    }

    if (setup_gpio(1) < 0) {
        fprintf(stderr, "GPIO initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed.\n");
        return EXIT_FAILURE;
    }

    if (init_motor_hat(PWM_FREQ) < 0) {
        fprintf(stderr, "MotorHAT initialization failed.\n");
        return EXIT_FAILURE;
    }

    int ret = init_motor_encoder_chip(SPI0_CE0);
    ret += init_motor_encoder_chip(SPI0_CE1);
    if (ret != 0) {
        fprintf(stderr, "Encoder chip initialization failed.\n");
        return EXIT_FAILURE;
    }

    setupTerminal();  // non-blocking key input setup

    int speed = 0;
    int direction = FORWARD;

    while (keep_running) {
        int ch = getKeyPressed();
        if (ch != -1 && ch != 255) {
            printf("Key: %c\n", ch);
            if (ch == 'w') {
                speed = 100; direction = FORWARD;
                run_motor(MOTORA, speed, direction);
                run_motor(MOTORB, speed, direction);
                run_motor(MOTORC, speed, direction);
            } else if (ch == 's') {
                speed = 100; direction = BACKWARD;
                run_motor(MOTORA, speed, direction);
                run_motor(MOTORB, speed, direction);
                run_motor(MOTORC, speed, direction);
            } else if (ch == 'x') {
                stop_motor(MOTORA);
                stop_motor(MOTORB);
                stop_motor(MOTORC);
            }
        }
        usleep(100000);
    }

    stop_motor(MOTORA);
    stop_motor(MOTORB);
    stop_motor(MOTORC);
    cleanupTerminal();

    bbSPIClose(SPI0_CE0);
    bbSPIClose(SPI0_CE1);
    gpioTerminate();
    cleanup_motor();
    terminate_gpio();

    return EXIT_SUCCESS;
}
