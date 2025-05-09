#include "physics.h"
#include <math.h>

double dt = 0.1;
int last_ticks_1 = 0;
int last_ticks_2 = 0;
int last_ticks_3 = 0;

double clamp(double d, double min, double max) {
    const double t = d < min ? min : d;
    return t > max ? max : t;
}

double pid_update(PID *pid, double error, double dt) {
    pid->integral += error * dt;
    double derivative = (error - pid->prev_error) / dt;
    pid->prev_error = error;

    double output =
        pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;

    // Clamp to motor PWM range
    // tbh idk if this is the proper pwm range
    // check this and -100, 100
    return clamp(output, -255, 255);
}

void compute_ik(double vx, double vy, double omega, double *v1, double *v2,
                double *v3) {
    *v1 = -0.5 * vx + (sqrt(3) / 2.0) * vy + R * omega;
    *v2 = -0.5 * vx - (sqrt(3) / 2.0) * vy + R * omega;
    *v3 = vx + R * omega;
}

double compute_velocity(int ticks, int *last_ticks, double dt) {
    int delta_ticks = ticks - *last_ticks;
    *last_ticks = ticks;
    double revs = delta_ticks / (4.0 * PULSES_PER_REV); // x4 decoding
    double speed = revs * 2 * PI * WHEEL_RADIUS / dt;   // m/s
    return speed;
}
