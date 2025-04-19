#ifndef MOTOR_ENCODER_H
#define MOTOR_ENCODER_H

#define CLEAR_COUNTER    0x20
#define CLEAR_STATUS     0x30
#define READ_COUNTER     0x60
#define READ_STATUS      0x70
#define WRITE_MODE0      0x88
#define WRITE_MODE1      0x90
#define READ_MODE0       0x48
#define READ_MODE1       0x50

#define FOURX_COUNT         0x03
#define FOURBYTE_COUNTER    0x00
#define THREEBYTE_COUNTER   0x01
#define TWOBYTE_COUNTER     0x02
#define ONEBYTE_COUNTER     0x03

#define SPI0_MOSI 10
#define SPI0_MISO 9
#define SPI0_SCLK 11
#define SPI0_CE0  8
#define SPI0_CE1  7

#define ENC_A_CS  SPI0_CE0
#define ENC_B_CS  SPI0_CE1
#define ENC_C_CS  26

#define PULSES_PER_REV 540.0
#define WHEEL_RADIUS 6.5
#define PI 3.141592654

int init_motor_encoder_chip(int chip_enable);
int read_motor_encoder_counter(int chip_enable);
int clear_motor_encoder_counter(int chip_enable);

#endif
