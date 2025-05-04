#ifndef LINE_H_
#define LINE_H_

#define NUM_LINE_SENSORS 4
// from left to right ->
#define LINE_1 13 // left side
#define LINE_2 19 // left side center
#define LINE_3 26 // right side center
#define LINE_4 6  // right side

// for the optional 5 sensor mode
#define LINE_5 -1

// for reading from the sensors
// if we have them all at each 'zone'
// would we handle them individually,
// and change direction
// based on which pinged?

extern volatile int go_left;
extern volatile int go_right;

int setup_line_sensors();

void *detect_line(void *args);

#endif /* ifndef LINE_H_ */
