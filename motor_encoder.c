#include "motor_encoder.h"
#include "pigpio.h"
#include <unistd.h>

int read_motor_encoder_counter(int chip_enable) {
    {
        char dataFromChip[20];
        bbSPIXfer(chip_enable, (char *)readCounterMsg, dataFromChip, 5);
        int result = (((int)dataFromChip[1]) << 24) +
                     (((int)dataFromChip[2]) << 16) +
                     (((int)dataFromChip[3]) << 8) + ((int)dataFromChip[4]);
        return (result);
    }
}

int clear_motor_encoder_counter(int chip_enable) {
    int ret;
    char dataFromChip[20];

    // Clear the counter
    ret = bbSPIXfer(chip_enable, (char *)clearCounter, dataFromChip, 1);
    // xfer succeeded
    if (ret >= 0) {
        ret = 0;
    }
    return (ret);
}

int init_motor_encoder_chip(int chip_enable) {

    int ret;
    char dataFromChip[20];

    ret = bbSPIOpen(chip_enable, SPI0_MISO, SPI0_MOSI, SPI0_SCLK, 100000,
                    0); //open SPI
    if (ret == 0)       // open succeeded
    {
        usleep(10000);
        //set MDR0 to 4x counter mode
        ret =
            bbSPIXfer(chip_enable, (char *)setMDR0, dataFromChip, 2); //Set MDR0

        //xfer succeeded
        if (ret >= 0) {
            usleep(10000);
            // set MDR1 to 4 byte counter mode
            ret = bbSPIXfer(chip_enable, (char *)setMDR1, dataFromChip,
                            2); //Set MDR1
            //xfer succeeded
            if (ret >= 0) {
                // Clear status
                ret = bbSPIXfer(chip_enable, (char *)clearStatus, dataFromChip,
                                1);
                if (ret >= 0) //xfer succeeded
                {
                    // Clear the counter
                    ret = clear_motor_encoder_counter(chip_enable);
                }
            }
        }
    }

    return (ret);
}
