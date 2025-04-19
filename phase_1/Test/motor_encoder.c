#include "motor_encoder.h"
#include <pigpio.h>
#include <unistd.h>

unsigned char BYTE_MODE[] = {ONEBYTE_COUNTER, TWOBYTE_COUNTER, THREEBYTE_COUNTER, FOURBYTE_COUNTER};
unsigned char setMDR0[] = {WRITE_MODE0, FOURX_COUNT};
unsigned char setMDR1[] = {WRITE_MODE1, FOURBYTE_COUNTER};
unsigned char clearStatus[] = {CLEAR_STATUS};
unsigned char clearCounter[] = {CLEAR_COUNTER};
unsigned char readCounterMsg[] = {READ_COUNTER, 0, 0, 0, 0};

int read_motor_encoder_counter(int chip_enable) {
    char dataFromChip[5];
    bbSPIXfer(chip_enable, (char *)readCounterMsg, dataFromChip, 5);
    int result = (((int)dataFromChip[1]) << 24) +
                 (((int)dataFromChip[2]) << 16) +
                 (((int)dataFromChip[3]) << 8) + ((int)dataFromChip[4]);
    return result;
}

int clear_motor_encoder_counter(int chip_enable) {
    char dataFromChip[1];
    int ret = bbSPIXfer(chip_enable, (char *)clearCounter, dataFromChip, 1);
    return (ret >= 0) ? 0 : ret;
}

int init_motor_encoder_chip(int chip_enable) {
    char dataFromChip[5];
    int ret = bbSPIOpen(chip_enable, SPI0_MISO, SPI0_MOSI, SPI0_SCLK, 100000, 0);
    if (ret == 0) {
        usleep(10000);
        ret = bbSPIXfer(chip_enable, (char *)setMDR0, dataFromChip, 2);
        if (ret >= 0) {
            usleep(10000);
            ret = bbSPIXfer(chip_enable, (char *)setMDR1, dataFromChip, 2);
            if (ret >= 0) {
                ret = bbSPIXfer(chip_enable, (char *)clearStatus, dataFromChip, 1);
                if (ret >= 0) {
                    ret = clear_motor_encoder_counter(chip_enable);
                }
            }
        }
    }
    return ret;
}
