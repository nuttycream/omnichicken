#include "line.h"
#include "constants.h"
#include "gpio.h"
#include "ipc.h"
#include "sig.h"

#include <stdio.h>
#include <string.h>

volatile int found_line;

volatile int go_left;
volatile int go_right;

volatile int edge_left;
volatile int edge_right;

// from left -> right
int four_sensors[4] = {LINE_1, LINE_2, LINE_3, LINE_4};
int five_sensors[5] = {LINE_0, LINE_1, LINE_2, LINE_3, LINE_4};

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

int setup_edge_sensors() {
    if (gpio == NULL) {
        fprintf(stderr, "error gpio not setup");
        return -1;
    }

    if (set_gpio_inp(EDGE_SENSOR_LEFT) < 0) {
        fprintf(stderr, "error failed to setup edge sensor left");
        return -1;
    }

    if (set_gpio_inp(EDGE_SENSOR_RIGHT) < 0) {
        fprintf(stderr, "error failed to setup edge sensor right");
        return -1;
    }

    return 0;
}

void *detect_edge(void *args) {

    return NULL;

    if (get_gpio(EDGE_SENSOR_LEFT) == 0) {
        edge_left = 1;
    } else if (get_gpio(EDGE_SENSOR_LEFT) == 1) {
        edge_left = 0;
    }

    if (get_gpio(EDGE_SENSOR_RIGHT) == 0) {
        edge_right = 1;
    } else if (get_gpio(EDGE_SENSOR_RIGHT) == 1) {
        edge_right = 0;
    }

    return NULL;
}

void mapped_logic_mode(int four_vals[4]) {
    int pattern = ((four_vals[0]) << 3) | ((four_vals[1]) << 2) |
                  ((four_vals[2]) << 1) | (four_vals[3]);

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
            // all four_sensors
            // detect a line
        default:
            break;
    }
}

// handle explicitly for 5 sensors
void weighted_average_mode(Shared *shared) {

    int weighted_sum = 0;
    int total_active = 0;
    int weights[5] = {-2, -1, 0, 1, 2};

    for (int i = 0; i < 4; i++) {
        int val = get_gpio(five_sensors[i]);
        weighted_sum += val * weights[i];
        total_active += val;
        shared->sensors[i] = val;
    }

    int average = total_active == 0 ? 999 : weighted_sum / total_active;

    // this is going to be mainly used
    // by the rgb detection
    // so when we lose the line
    // we can also check for a color
    if (total_active > 0) {
        found_line = 1;
    } else {
        found_line = 0;
    }

    if (average == 999) {
        // no line found?
    } else if (average == 0) {
        go_left = 0;
        go_right = 0;
    } else if (average > 0) {
        go_right = 1;
    } else if (average < 0) {
        go_left = 1;
    }
}

void two_sensor_mode() {
    // we only care for the inner sensors here
    // specifically LINE_2 and LINE_3

    // old line_3
    if (get_gpio(LINE_2) == 0) {
        go_left = 1;
    } else if (get_gpio(LINE_2) == 1) {
        go_left = 0;
    }

    // old line_4
    if (get_gpio(LINE_3) == 0) {
        go_right = 1;
    } else if (get_gpio(LINE_3) == 1) {
        go_right = 0;
    }
}

void *detect_line(void *args) {

    Shared *shared = args;

    while (keep_running) {

        if (shared->sensor_mode == 0) {
            // helper for storing it in shared
            // sensors
            // might refactor who knows
            int four_vals[4];
            for (int i = 0; i < 4; i++) {
                four_vals[i] = get_gpio(four_sensors[i]);
                shared->sensors[i] = four_vals[i];
            }
            mapped_logic_mode(four_vals);
        } else if (shared->sensor_mode == 1) {
            weighted_average_mode(shared);
        } else if (shared->sensor_mode == 2) {
            two_sensor_mode();
        }

        shared->go_left = go_left;
        shared->go_right = go_right;
    }

    return NULL;
}
