/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: nuttycream
*
* Project:: Final Project
*
* File:: motor_encoder.h
*
* Description::
*
* **************************************************************************/
#ifndef MOTOR_ENCODER_H
#define MOTOR_ENCODER_H

#define CLEAR_COUNTER   0x20
#define CLEAR_STATUS    0x30
#define READ_COUNTER    0x60
#define WRITE_MODE0     0x88
#define WRITE_MODE1     0x90

#define FOURX_COUNT     0x03
#define FOURBYTE_COUNTER 0x00

extern unsigned char setMDR0[2];
extern unsigned char setMDR1[2];
extern unsigned char clearStatus[1];
extern unsigned char clearCounter[1];
extern unsigned char readCounterMsg[5];

int init_motor_encoder_chip(int chip_enable);
int read_motor_encoder_counter(int chip_enable);
int clear_motor_encoder_counter(int chip_enable);

#endif
