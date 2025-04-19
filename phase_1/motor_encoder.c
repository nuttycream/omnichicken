/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: nuttycream
*
* Project:: Final Project
*
* File:: motor_encoder.c
*
* Description::
*
* **************************************************************************/
#include "motor_encoder.h"
#include <pigpio.h>
#include <unistd.h>

unsigned char setMDR0[] = {WRITE_MODE0, FOURX_COUNT};
unsigned char setMDR1[] = {WRITE_MODE1, FOURBYTE_COUNTER};
unsigned char clearStatus[] = {CLEAR_STATUS};
unsigned char clearCounter[] = {CLEAR_COUNTER};
unsigned char readCounterMsg[] = {READ_COUNTER, 0, 0, 0, 0};

int init_motor_encoder_chip(int chip_enable) {
    char dummy[10];
    if (bbSPIOpen(chip_enable, 9, 10, 11, 100000, 0) != 0) return -1;
    usleep(10000);
    bbSPIXfer(chip_enable, setMDR0, dummy, 2);
    bbSPIXfer(chip_enable, setMDR1, dummy, 2);
    bbSPIXfer(chip_enable, clearStatus, dummy, 1);
    bbSPIXfer(chip_enable, clearCounter, dummy, 1);
    return 0;
}

int read_motor_encoder_counter(int chip_enable) {
    char data[5];
    bbSPIXfer(chip_enable, readCounterMsg, data, 5);
    return ((int)data[1] << 24) | ((int)data[2] << 16) | ((int)data[3] << 8) | (int)data[4];
}

int clear_motor_encoder_counter(int chip_enable) {
    char dummy[10];
    return bbSPIXfer(chip_enable, clearCounter, dummy, 1);
}
