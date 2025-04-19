#include <stdio.h>
#include "init.h"
#include "control.h"
#include "keyboard.h"
#include "signal.h"

int main() {
    setup_signal_handler();
    initialize_all();
    start_main_loop();
    return 0;
}
