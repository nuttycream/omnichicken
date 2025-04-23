#include "obstacle.h"
#include "gpio.h"
//#include "sig.h"
#include "unistd.h"

#include <signal.h>
#include <stdio.h>

volatile int obstacle_detected = 0;

long long start = 0, end = 0, pulse = 0;
float distance = 0;
int timeout_amt = 0;

static volatile sig_atomic_t keep_running = 1;

static void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

int setup_obstacle() {

    if (signal(SIGINT, sig_handler) == SIG_ERR) {
        fprintf(stderr, "sig handler failed for obstacle\n");
        return EXIT_FAILURE;
    }

    if (set_gpio_inp(ECHO_PIN) < 0) {
        return -1;
    }
    if (set_gpio_out(TRIG_PIN) < 0) {
        return -1;
    }

    if (clear_gpio(TRIG_PIN) < 0) {
        return -1;
    }

    return 0;
}

void *detect_obstacle(void *args) {

    while (keep_running) {
        if (clear_gpio(TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to clear trig pin initial\n");
            return NULL;
        }

        // TODO: must not hardcode
        usleep(2);

        if (toggle_gpio(1, TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to send trig pulse\n");
            return NULL;
        }

        usleep(TRIGGER_RATE);

        if (clear_gpio(TRIG_PIN) < 0) {
            fprintf(stderr, "error: failed to clear trig pin after pulse\n");
            return NULL;
        }

        timeout_amt = 0;

        while (!(get_gpio(ECHO_PIN)) && timeout_amt < 30000) {
            timeout_amt++;
            usleep(1);
        }

        // return -1 for now since we need to continue
        // from the main while loop?
        if (timeout_amt >= 30000) {
            fprintf(stderr, "error: timedout waiting for echo pulse start\n");
            usleep(60000);
            continue;
        }

        start = get_microseconds();

        timeout_amt = 0;

        while (get_gpio(ECHO_PIN) && timeout_amt < 30000) {
            timeout_amt++;
            usleep(1);
        }

        if (timeout_amt >= 30000) {
            fprintf(stderr, "error: timedout waiting for echo pulse end\n");
            usleep(60000);
            continue;
        }

        end = get_microseconds();

        pulse = end - start;
        distance = get_cm(pulse);

        // SET VOLTATILE POINTER HERE
        if (distance <= SAFE_DISTANCE_CM) {
            obstacle_detected = 1;
        } else {
            obstacle_detected = 0;
        }
    }

    return NULL;
}

long long get_microseconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ts.tv_sec * 1000000LL) + (ts.tv_nsec / 1000);
}

float get_cm(long long pulse) { return (pulse * 0.034) / 2.0; }
