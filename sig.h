#ifndef SIG_H_
#define SIG_H_

#include <signal.h>

extern volatile sig_atomic_t keep_running;

// set this up after pigpio init
void setup_sig_handle(void);

#endif /* ifndef SIG_H_ */
