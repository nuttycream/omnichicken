#include "sig.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

volatile sig_atomic_t keep_running = 1;

static void sig_handler(int _) {
    (void)_;
    keep_running = 0;
}

void setup_sig_handle(void) {
    if (signal(SIGINT, sig_handler) == SIG_ERR) {
        fprintf(stderr, "gpio initialization failed.\n");
    }
}
