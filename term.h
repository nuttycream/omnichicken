#ifndef TERM_H_
#define TERM_H_

#include <termios.h>

extern volatile int allow_man_ctrl;

// should we have this on a seperate thread
// to listen for inputs to queue?
void *listen_input(void *args);

void reset_terminal_mode();
void set_conio_terminal_mode();
int kbhit();
int getch();

#endif
