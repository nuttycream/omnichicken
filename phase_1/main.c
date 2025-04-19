/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: nuttycream
*
* Project:: Final Project
*
* File:: main.c
*
* Description::
*
* **************************************************************************/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <pigpio.h>
#include <fcntl.h>
#include <termios.h>
#include "robot.h"
#include "motor_encoder.h"

int main() {
    printf("Starting robot controller...\n");

    if (gpioInitialise() < 0) {
        fprintf(stderr, "Failed to initialize pigpio.\n");
        return 1;
    } else {
        printf("pigpio initialized successfully!\n");
    }

    setNonBlockingInput();
    srand(time(NULL));

    printf("Initializing motor encoders...\n");
    init_motor_encoder_chip(ENC_A_CS);
    init_motor_encoder_chip(ENC_B_CS);
    init_motor_encoder_chip(ENC_C_CS);

    printf("Encoders initialized. Entering main loop.\n");

    // Initialize PID controllers for each motor (A, B, C)
    PID pidA = {0.6, 0.1, 0.05, 0, 0};
    PID pidB = {0.6, 0.1, 0.05, 0, 0};
    PID pidC = {0.6, 0.1, 0.05, 0, 0};

    Movement movement = STOP;
    double targetSpeed = 30.0;
    int lastA = 0, lastB = 0, lastC = 0;

    while (1) {
        char ch = getchar();
        if (ch != EOF) {
            printf("Key pressed: %c\n", ch);
            if (ch == 'w') movement = FORWARD;
            else if (ch == 's') movement = BACKWARD;
            else if (ch == 'a') movement = ROTATE_LEFT;
            else if (ch == 'd') movement = ROTATE_RIGHT;
            else if (ch == 'x') movement = STOP;
        }

        float distance = getDistanceCM();
        printf("Distance: %.2f cm | Movement: %d\n", distance, movement);

        if (distance < OBSTACLE_THRESHOLD_CM && movement == FORWARD) {
            printf("\nObstacle at %.2f cm — Avoiding...\n", distance);
            stopAllMotors(); sleep(1);

            int turnLeft = rand() % 2;
            Movement avoidTurn = turnLeft ? ROTATE_LEFT : ROTATE_RIGHT;
            Movement returnTurn = turnLeft ? ROTATE_RIGHT : ROTATE_LEFT;

            applyMovement(avoidTurn);
            int turnStart = read_motor_encoder_counter(ENC_A_CS);
            while (abs(read_motor_encoder_counter(ENC_A_CS) - turnStart) < 200) usleep(5000);
            stopAllMotors(); sleep(1);

            applyMovement(FORWARD);
            int fwdStart = read_motor_encoder_counter(ENC_A_CS);
            double distPulses = (50.0 / (2 * PI * WHEEL_RADIUS)) * 4 * PULSES_PER_REV;
            while ((read_motor_encoder_counter(ENC_A_CS) - fwdStart) < (int)distPulses) usleep(5000);
            stopAllMotors(); sleep(1);

            applyMovement(returnTurn);
            int turnBackStart = read_motor_encoder_counter(ENC_A_CS);
            while (abs(read_motor_encoder_counter(ENC_A_CS) - turnBackStart) < 200) usleep(5000);
            stopAllMotors(); sleep(1);

            movement = FORWARD;
            applyMovement(movement);
            continue;
        }

        applyMovement(movement);

        int countA = read_motor_encoder_counter(ENC_A_CS);
        int countB = read_motor_encoder_counter(ENC_B_CS);
        int countC = read_motor_encoder_counter(ENC_C_CS);

        int deltaA = countA - lastA, deltaB = countB - lastB, deltaC = countC - lastC;
        lastA = countA; lastB = countB; lastC = countC;

        double revA = deltaA / (4.0 * PULSES_PER_REV);
        double revB = deltaB / (4.0 * PULSES_PER_REV);
        double revC = deltaC / (4.0 * PULSES_PER_REV);

        double speedA = revA * (2 * PI * WHEEL_RADIUS);
        double speedB = revB * (2 * PI * WHEEL_RADIUS);
        double speedC = revC * (2 * PI * WHEEL_RADIUS);

        int pwmA = (int)updatePID(&pidA, targetSpeed, speedA);
        int pwmB = (int)updatePID(&pidB, targetSpeed, speedB);
        int pwmC = (int)updatePID(&pidC, targetSpeed, speedC);

        setMotorSpeed(A_PWM, pwmA);
        setMotorSpeed(B_PWM, pwmB);
        setMotorSpeed(C_PWM, pwmC);

        printf("PWM: A=%d B=%d C=%d | Speed: A=%.2f B=%.2f C=%.2f cm/s\r",
               pwmA, pwmB, pwmC, speedA, speedB, speedC);
        fflush(stdout);

        usleep(100000);
    }

    gpioTerminate();
    return 0;
}
