
// extracted from main.c
// so we can pass this
// around whereever

#ifndef CONSTANTS_H_
#define CONSTANTS_H_

#define MOTORA 0
#define MOTORB 1
#define MOTORC 2

#define PWM_FREQ 100

#define FORWARD 0
#define BACKWARD 1
#define ROTATE_LEFT 2
#define ROTATE_RIGHT 3

#define MAX_SPEED 100
#define MIN_SPEED 0

// rate of acceleration/de-acceleration
// 100ms default
#define RATE 100000

// for multithreading in main.c
#define THREAD_CNT 3

// preprocessor to allow for
// wasd controls
#define ALLOW_MAN_CTRL 1

#endif /* ifndef CONSTANTS_H_ */
