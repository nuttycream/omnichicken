#include "line.h"
#include "gpio.h"
#include "sig.h"

#include <stdio.h>
#include <string.h>

volatile int found_line = 0;
volatile int go_left;
volatile int go_right;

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

void *detect_line(void *args) {

    while (keep_running) {

        if (get_gpio(LINE_3) == 0) {
            go_left = 1;
        } else if (get_gpio(LINE_3) == 1) {
            go_left = 0;
        }

        if (get_gpio(LINE_4) == 0) {
            go_right = 1;
        } else if (get_gpio(LINE_4) == 1) {
            go_right = 0;
        }
    }

    return NULL;
}
