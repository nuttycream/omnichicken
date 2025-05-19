#include "term.h"
#include "constants.h"
#include "ipc.h"
#include "sig.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

static struct termios orig_termios;

void *listen_input(void *args) {
    Shared *shared = args;

    while (keep_running) {
        if (kbhit()) {
            char ch = getch();

            if (ch == 'r' || ch == 'R') {
                shared->bot_mode = (shared->bot_mode + 1) % 4;

                char *modes[4] = {"Line Following", "Obstacle", "Manual Ctrl",
                                  "Wander"};
                printf("Switched to %s mode\n", modes[shared->bot_mode]);
                continue;
            }

            // switch sensor mode
            if (ch == 't' || ch == 'T') {
                shared->sensor_mode = (shared->sensor_mode + 1) % 3;

                char *modes[3] = {"4 sensor mapped logic",
                                  "5 sensor weighted average",
                                  "2 sensor simple mode"};

                printf("Switched to %s mode\n", modes[shared->sensor_mode]);
                continue;
            }

            // switch obstacle mode
            if (ch == 'z' || ch == 'Z') {
                shared->obstacle_mode = !shared->obstacle_mode;

                const char *modes[2] = {"tracking", "avoidance"};

                printf("Switched to obstacle %s mode\n",
                       modes[shared->sensor_mode]);
                continue;
            }

            if (ch == 'y' || ch == 'Y') {
                shared->allow_rgb = !shared->allow_rgb;

                const char *modes[2] = {"detecting rgb", "ignoring rgb"};

                printf("Switched to %s mode\n", modes[shared->allow_rgb]);
                continue;
            }

            if (shared->bot_mode == MANUAL_CTRL_MODE) {
                switch (ch) {
                    case 'w':
                        shared->direction = FORWARD;
                        break;
                    case 's':
                        shared->direction = BACKWARD;
                        break;
                    case 'e':
                        shared->direction = ROTATE_LEFT;
                        break;
                    case 'q':
                        shared->direction = ROTATE_RIGHT;
                        break;
                    case 'x':
                        shared->direction = -1;
                        break;
                }
            }
        }

        usleep(10000);
    }

    return NULL;
}

void reset_terminal_mode() { tcsetattr(0, TCSANOW, &orig_termios); }

void set_conio_terminal_mode() {
    struct termios new_termios;
    tcgetattr(0, &orig_termios);
    new_termios = orig_termios;
    // for some reason the original code called for
    // ECHO_PIN which was defined in obstacle.h
    // as ECHO_PIN 23 small fix to ECHO from termios.h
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
    if ((r = read(0, &c, sizeof(c))) < 0)
        return r;
    else
        return c;
}
