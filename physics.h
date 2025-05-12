#ifndef PHYSICS_H_
#define PHYSICS_H_

#define PULSES_PER_REV 540.0
#define WHEEL_RADIUS 0.06 // in meters 6.5cm
#define PI 3.1415
#define D 0.15     // distance from center to wheel, in meters
#define SQRT 0.866 // sqrt(3) / 2.0

extern double dt;
extern int last_ticks_1;
extern int last_ticks_2;
extern int last_ticks_3;

// pid for error
// smoothing(?)
typedef struct {
    float kp, ki, kd;
    float integral;
    float prev_error;
} PID;

double pid_update(PID *pid, double error, double dt);

void compute_ik(double vx, double vy, double omega, double *v1, double *v2,
                double *v3);

double compute_velocity(int ticks, int *last_ticks, double dt);

#endif //! PHYSICS_H_
