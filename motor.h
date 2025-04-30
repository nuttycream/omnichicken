#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>

// gpio config for motor hat
#define PWMA PCA_CHANNEL_0
#define AIN1 PCA_CHANNEL_1
#define AIN2 PCA_CHANNEL_2
#define PWMB PCA_CHANNEL_5
#define BIN1 PCA_CHANNEL_3
#define BIN2 PCA_CHANNEL_4

// see i2cdetect -y 1
#define MOTORHAT_1 0x40
#define MOTORHAT_2 0x50

// initialize motor hat
// accepts PWM frequency
int init_motor_hat(uint16_t frequency);

// run motor
// motor can be:
//  -> 0: MA
//  -> 1: MB
//  -> 2: MC
// direction is either:
//  -> 0: backward
//  -> 1: forward
// speed is in percentage
int run_motor(int motor, int speed, int direction);

// transition motor between two speeds
// smoothly rather than abruptly switching between
// them
int transition_motor_speed(int motor, int old_speed, int new_speed,
                           int old_direction, int new_direction);

// stop motor
// motor can be:
//  -> 0: MA
//  -> 1: MB
//  -> 2: MC
int stop_motor(int motor);

// cleanup motor driver hat
int cleanup_motor();

#endif // !MOTOR_H_
