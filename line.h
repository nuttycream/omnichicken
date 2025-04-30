#ifndef LINE_H_
#define LINE_H_

#define NUM_LINE_SENSORS 4
// 6 13 19 26
#define LINE_1 6  // right side
#define LINE_4 26 // right side center
#define LINE_3 19 // left side center
#define LINE_2 13 // left side
// do we define each gpio sensor here?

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
