
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>
#include "gpio.h"
#include "motor.h"
#include "motor_encoder.h"
#include "pigpio.h"

#define MOTORA 0
#define MOTORB 1
#define MOTORC 2

#define FORWARD 0
#define BACKWARD 1
#define STRAFE_LEFT 2
#define STRAFE_RIGHT 3

#define PWM_FREQ 100

static struct termios orig_termios;

void reset_terminal_mode() {
    tcsetattr(0, TCSANOW, &orig_termios);
}

void set_conio_terminal_mode() {
    struct termios new_termios;
    tcgetattr(0, &orig_termios);
    new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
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
    if ((r = read(0, &c, sizeof(c))) < 0) return r;
    else return c;
}

static volatile sig_atomic_t keep_running = 1;

void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

int main() {
    if (signal(SIGINT, sig_handler) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    if (setup_gpio(1) < 0) {
        fprintf(stderr, "GPIO setup failed\n");
        return EXIT_FAILURE;
    }

    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed\n");
        return EXIT_FAILURE;
    }

    if (init_motor_hat(PWM_FREQ) < 0) {
        fprintf(stderr, "motor hat initialization failed\n");
        return EXIT_FAILURE;
    }

    if (init_motor_encoder_chip(SPI0_CE0) != 0 || init_motor_encoder_chip(SPI0_CE1) != 0) {
        fprintf(stderr, "motor encoder initialization failed\n");
        return EXIT_FAILURE;
    }

    printf("Use WASD to control, Q/E to strafe, X to stop. CTRL+C to exit.\n");
    set_conio_terminal_mode();

    int direction = -1;

    while (keep_running) {
        if (kbhit()) {
            char ch = getch();
            switch (ch) {
                case 'w': direction = FORWARD; break;
                case 's': direction = BACKWARD; break;
                case 'q': direction = STRAFE_LEFT; break;
                case 'e': direction = STRAFE_RIGHT; break;
                case 'x': direction = -1;
                          stop_motor(MOTORA);
                          stop_motor(MOTORB);
                          stop_motor(MOTORC);
                          continue;
            }

            if (direction == FORWARD) {
                run_motor(MOTORA, 100, FORWARD);
                run_motor(MOTORB, 100, FORWARD);
                run_motor(MOTORC, 100, FORWARD);
            } else if (direction == BACKWARD) {
                run_motor(MOTORA, 100, BACKWARD);
                run_motor(MOTORB, 100, BACKWARD);
                run_motor(MOTORC, 100, BACKWARD);
            } else if (direction == STRAFE_LEFT) {
                run_motor(MOTORA, 100, BACKWARD);
                run_motor(MOTORB, 100, FORWARD);
                run_motor(MOTORC, 100, BACKWARD);
            } else if (direction == STRAFE_RIGHT) {
                run_motor(MOTORA, 100, FORWARD);
                run_motor(MOTORB, 100, BACKWARD);
                run_motor(MOTORC, 100, FORWARD);
            }
        }

        usleep(100000);
    }

    stop_motor(MOTORA);
    stop_motor(MOTORB);
    stop_motor(MOTORC);
    gpioTerminate();
    return 0;
}
