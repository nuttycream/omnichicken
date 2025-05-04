#include "line.h"
#include "gpio.h"
#include "ipc.h"
#include "sig.h"

#include <stdio.h>
#include <string.h>

volatile int found_line = 0;
volatile int go_left;
volatile int go_right;

// from left -> right
int sensors[4] = {LINE_1, LINE_2, LINE_3, LINE_4};

int setup_line_sensors() {

    if (gpio == NULL) {
        fprintf(stderr, "error gpio not setup");
        return -1;
    }

    if (set_gpio_inp(LINE_1) < 0) {
        fprintf(stderr, "error failed to setup line sensor 1");
        return -1;
    }
    if (set_gpio_inp(LINE_2) < 0) {
        fprintf(stderr, "error failed to setup line sensor 2");
        return -1;
    }
    if (set_gpio_inp(LINE_3) < 0) {
        fprintf(stderr, "error failed to setup line sensor 3");
        return -1;
    }
    if (set_gpio_inp(LINE_4) < 0) {
        fprintf(stderr, "error failed to setup line sensor 4");
        return -1;
    }

    return 0;
}

void mapped_logic_four_sensor_mode() {
    int pattern = (get_gpio(sensors[0]) << 3) | (get_gpio(sensors[1]) << 2) |
                  (get_gpio(sensors[2]) << 1) | get_gpio(sensors[3]);

    // reset per
    go_left = 0;
    go_right = 0;

    // legend
    // 0 -> means no line detected
    // 1 -> means line detected
    switch (pattern) {
        case 0b0001:
            go_right = 1;
            break;
        case 0b0010:
            go_right = 1;
            break;
        case 0b0011:
            go_right = 1;
            break;
        case 0b0110:
            // go straight
            go_left = 0;
            go_right = 0;
            break;
        case 0b0111:
            go_left = 1;
            break;
        case 0b1000:
            go_left = 1;
            break;
        case 0b0100:
            go_left = 1;
            break;
        case 0b1011:
            go_left = 1;
            break;
        case 0b1110:
            go_right = 1;
            break;
        case 0b1100:
            go_left = 1;
            break;
        case 0b1101:
            go_left = 1;
            break;

        // for these next cases
        // do nothing else for now
        // continue its previous action
        // meaning it will either right
        // or left indefinitely
        // until it catches the
        // line again
        // until we have proper backtracking
        case 0b1001:
            // we somehow detect a line
            // on both outsides
            // probably trigger
            // backtracking here
        case 0b0101:
        case 0b1010:
            // same idea here
            // line is detected
            // at awkward parts
        case 0b0000:
            // we lost the line
            // this will happen temporarily
            // i believe, as we do a
            // pivoted turn
        case 0b1111:
            // all sensors
            // detect a line
        default:
            break;
    }
}

void *detect_line(void *args) {

    Shared *shared = args;

    while (keep_running) {

        // default 4 sensors
        if (shared->sensor_mode == 0) {
            mapped_logic_four_sensor_mode();
        }
    }

    return NULL;
}
