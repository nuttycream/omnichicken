#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>
#include "control.h"
#include "motor_encoder.h"
#include "robot.h"
#include "keyboard.h"

void start_main_loop() {
    PID pidA = {0.6, 0.1, 0.05, 0, 0};
    PID pidB = {0.6, 0.1, 0.05, 0, 0};
    PID pidC = {0.6, 0.1, 0.05, 0, 0};

    Movement movement = STOP;
    double targetSpeed = 30.0;
    int lastA = 0, lastB = 0, lastC = 0;

    srand(time(NULL));

    while (1) {
        char ch = get_keypress();
        if (ch != 0 && ch != EOF && ch != (char)255) {
            if (ch == 'w') movement = FORWARD;
            else if (ch == 's') movement = BACKWARD;
            else if (ch == 'a') movement = ROTATE_LEFT;
            else if (ch == 'd') movement = ROTATE_RIGHT;
            else if (ch == 'x') movement = STOP;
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

        fflush(stdout);
        usleep(100000);
    }
}
