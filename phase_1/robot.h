/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: nuttycream
*
* Project:: Final Project
*
* File:: robot.h
*
* Description::
*
* **************************************************************************/
#ifndef ROBOT_H
#define ROBOT_H

#include <stdint.h>

typedef struct {
    double kp, ki, kd;
    double prev_error;
    double integral;
} PID;

typedef enum {
    STOP,
    FORWARD,
    BACKWARD,
    ROTATE_LEFT,
    ROTATE_RIGHT
} Movement;

#define A_IN1 17
#define A_IN2 27
#define A_PWM 18
#define B_IN1 22
#define B_IN2 23
#define B_PWM 13
#define C_IN1 24
#define C_IN2 25
#define C_PWM 13

#define ENC_A_CS 8
#define ENC_B_CS 7
#define ENC_C_CS 26

#define TRIG_PIN 5
#define ECHO_PIN 6
#define OBSTACLE_THRESHOLD_CM 20.0
#define PULSES_PER_REV 540.0
#define WHEEL_RADIUS 6.5
#define PI 3.141592654

void setMotorDirection(int in1, int in2, int forward);
void setMotorSpeed(int pwmPin, int speed);
void stopAllMotors();
float getDistanceCM();
int readEncoder(int csPin);
double updatePID(PID *pid, double setpoint, double actual);
void applyMovement(Movement move);
void setNonBlockingInput();

#endif