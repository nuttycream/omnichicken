#ifndef LINE_H_
#define LINE_H_

#define NUM_LINE_SENSORS 4
// from left to right ->
// for the optional 5 sensor mode
#define LINE_0 5  //tgemp
#define LINE_1 6  // left side
#define LINE_2 13 // left side center
#define LINE_3 19 // right side center
#define LINE_4 26 // right side

// for reading from the sensors
// if we have them all at each 'zone'
// would we handle them individually,
// and change direction
// based on which pinged?

// for rgb
extern volatile int found_line;

extern volatile int go_left;
extern volatile int go_right;

extern volatile int edge_left;
extern volatile int edge_right;

int setup_line_sensors();
int setup_edge_sensors();

void *detect_edge(void *args);
void *detect_line(void *args);

#endif /* ifndef LINE_H_ */
