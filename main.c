#include "motor_encoder.h"
#include "pigpio.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PULSES_PER_REV 540.0
#define PI 3.141592654
#define WHEEL_RADIUS 6.5

int main(int argc, char *argv[]) {
    int ret;

    if (gpioInitialise() < 0) {
        fprintf(stderr, "pigpio initialization failed.\n");
        return 1;
    }

    ret = init_motor_encoder_chip(SPI0_CE0);
    if (ret != 0) {
        printf("Error initializing the LS7336R chip.  Error code: %d\n", ret);
    }

    int lastCountA = 0;
    for (int j = 0; j < 20; j++) {
        int resultA = read_motor_encoder_counter(SPI0_CE0);
        double revsPerSecA = ((resultA - lastCountA) / (4 * PULSES_PER_REV));
        double speedA = revsPerSecA * (2 * PI * WHEEL_RADIUS);
        printf("Count: %d, Revolutions: %f, Speed: %f, delta: %d\n", resultA,
               revsPerSecA, speedA, resultA - lastCountA);
        lastCountA = resultA;
        sleep(1);
    }

    bbSPIClose(SPI0_CE0);
    //bbSPIClose(SPI0_CE1);

    gpioTerminate();

    return EXIT_SUCCESS;
}
