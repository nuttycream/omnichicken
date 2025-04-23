#include <signal.h>

extern volatile sig_atomic_t keep_running;

extern void sig_handler(int _);
