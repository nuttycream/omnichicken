#ifndef LINE_H_
#define LINE_H_

#define NUM_LINE_SENSORS 5

// do we define each gpio sensor here?

// for reading from the sensors
// if we have them all at each 'zone'
// would we handle them individually,
// and change direction
// based on which pinged?

extern volatile int found_line;

int setup_line_sensors();

void *follow_line(void *args);

#endif /* ifndef LINE_H_ */
