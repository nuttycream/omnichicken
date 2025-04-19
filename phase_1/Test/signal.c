#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <pigpio.h>
#include "robot.h"

void handle_sigint(int sig) {
    stopAllMotors();
    gpioTerminate();

    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);

    exit(0);
}

void setup_signal_handler() {
    signal(SIGINT, handle_sigint);
}
