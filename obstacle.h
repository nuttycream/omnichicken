
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define TRIG_PIN 18
#define ECHO_PIN 23

#define SAFE_DISTANCE_CM 20
#define FAR_DISTANCE_CM 40
#define NOT_DETECT 80

#define TRIGGER_RATE 10

extern volatile int obstacle_detected;

void obstacle_tracking();
void obstacle_avoidance();
int setup_obstacle();
void *detect_obstacle(void *args);
long long get_microseconds();
float get_cm(long long pulse);
