
#include "gpio.h"
#include "motor.h"
#include "motor_encoder.h"
#include "pigpio.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include "terminal_control.h"


#define MOTORA 0
#define MOTORB 1
#define MOTORC 2

#define MOTORHAT1 0x40
#define MOTORHAT2 0x50

#define PWM_FREQ 100
#define FORWARD 0
#define BACKWARD 1
#define STRAFE_LEFT 2
#define STRAFE_RIGHT 3

#define RATE 200000

static volatile sig_atomic_t keep_running = 1;

static void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

int getKeyPressed() {
    struct termios oldt, newt;
    int ch = -1;
    int tty_fd = open("/dev/tty", O_RDWR);

    if (tty_fd == -1) {
        perror("open /dev/tty failed");
        return -1;
    }

    tcgetattr(tty_fd, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(tty_fd, TCSANOW, &newt);
    fcntl(tty_fd, F_SETFL, O_NONBLOCK);
    char c;
    if (read(tty_fd, &c, 1) > 0) {
        ch = (int)c;
    }
    tcsetattr(tty_fd, TCSANOW, &oldt);
    close(tty_fd);
    return ch;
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

    if (init_motor_hat(PWM_FREQ) < 0) {
        fprintf(stderr, "motorhats initialization failed.\n");
        return EXIT_FAILURE;
    }

    int ret = init_motor_encoder_chip(SPI0_CE0);
    ret += init_motor_encoder_chip(SPI0_CE1);
    if (ret != 0) {
        fprintf(stderr, "err initializing the LS7336R chip.\n");
        return EXIT_FAILURE;
    }

    int speed = 0;
    int direction = FORWARD;
    int motora_active = 0, motorb_active = 0, motorc_active = 0;

    while (keep_running) {
        int ch = getKeyPressed();
        if (ch != -1 && ch != 255) {
            printf("Key: %c\n", ch);
            if (ch == 'w') {
                speed = 100;
                direction = FORWARD;
                motora_active = motorb_active = motorc_active = 1;
            } else if (ch == 's') {
                speed = 100;
                direction = BACKWARD;
                motora_active = motorb_active = motorc_active = 1;
            } else if (ch == 'q') {
                speed = 100;
                direction = STRAFE_LEFT;
                motora_active = motorb_active = motorc_active = 1;
            } else if (ch == 'e') {
                speed = 100;
                direction = STRAFE_RIGHT;
                motora_active = motorb_active = motorc_active = 1;
            } else if (ch == 'x') {
                motora_active = motorb_active = motorc_active = 0;
                stop_motor(MOTORA);
                stop_motor(MOTORB);
                stop_motor(MOTORC);
            }
        }

        if (motora_active || motorb_active || motorc_active) {
            if (direction == FORWARD) {
                run_motor(MOTORA, speed, FORWARD);
                run_motor(MOTORB, speed, FORWARD);
                run_motor(MOTORC, speed, FORWARD);
            } else if (direction == BACKWARD) {
                run_motor(MOTORA, speed, BACKWARD);
                run_motor(MOTORB, speed, BACKWARD);
                run_motor(MOTORC, speed, BACKWARD);
            } else if (direction == STRAFE_LEFT) {
                run_motor(MOTORA, speed, BACKWARD);
                run_motor(MOTORB, speed, FORWARD);
                run_motor(MOTORC, speed, BACKWARD);
            } else if (direction == STRAFE_RIGHT) {
                run_motor(MOTORA, speed, FORWARD);
                run_motor(MOTORB, speed, BACKWARD);
                run_motor(MOTORC, speed, FORWARD);
            }
        }

        usleep(100000);
    }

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
