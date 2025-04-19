/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: nuttycream
*
* Project:: Final Project
*
* File:: robot.c
*
* Description::
*
* **************************************************************************/
#include <pigpio.h>
#include <unistd.h>
#include <stdio.h>
#include <math.h>
#include <termios.h>
#include <fcntl.h>
#include "robot.h"

void setMotorDirection(int in1, int in2, int forward) {
    gpioWrite(in1, forward ? 1 : 0);
    gpioWrite(in2, forward ? 0 : 1);
}

void setMotorSpeed(int pwmPin, int speed) {
    int duty = fmin(fmax(speed, 0), 255);
    gpioPWM(pwmPin, duty);
}

void stopAllMotors() {
    gpioPWM(A_PWM, 0);
    gpioPWM(B_PWM, 0);
    gpioWrite(A_IN1, 0); gpioWrite(A_IN2, 0);
    gpioWrite(B_IN1, 0); gpioWrite(B_IN2, 0);
    gpioWrite(C_IN1, 0); gpioWrite(C_IN2, 0);
}

float getDistanceCM() {
    gpioTrigger(TRIG_PIN, 10, 1);
    while (gpioRead(ECHO_PIN) == 0);
    uint32_t start = gpioTick();
    while (gpioRead(ECHO_PIN) == 1);
    uint32_t end = gpioTick();
    return (end - start) / 58.0;
}

int readEncoder(int csPin) {
    unsigned char readCounterMsg[] = { 0x60, 0, 0, 0, 0 };
    char data[5];
    bbSPIXfer(csPin, readCounterMsg, data, 5);
    return ((int)data[1] << 24) | ((int)data[2] << 16) | ((int)data[3] << 8) | (int)data[4];
}

double updatePID(PID *pid, double setpoint, double actual) {
    double error = setpoint - actual;
    pid->integral += error;
    double derivative = error - pid->prev_error;
    pid->prev_error = error;
    return pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
}

void applyMovement(Movement move) {
    switch (move) {
        case FORWARD:
            setMotorDirection(A_IN1, A_IN2, 1);
            setMotorDirection(B_IN1, B_IN2, 0);
            setMotorDirection(C_IN1, C_IN2, 0);
            break;
        case BACKWARD:
            setMotorDirection(A_IN1, A_IN2, 0);
            setMotorDirection(B_IN1, B_IN2, 1);
            setMotorDirection(C_IN1, C_IN2, 1);
            break;
        case ROTATE_LEFT:
            setMotorDirection(A_IN1, A_IN2, 0);
            setMotorDirection(B_IN1, B_IN2, 0);
            setMotorDirection(C_IN1, C_IN2, 0);
            break;
        case ROTATE_RIGHT:
            setMotorDirection(A_IN1, A_IN2, 1);
            setMotorDirection(B_IN1, B_IN2, 1);
            setMotorDirection(C_IN1, C_IN2, 1);
            break;
        case STOP:
        default:
            stopAllMotors(); break;
    }
}

void setNonBlockingInput() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
}