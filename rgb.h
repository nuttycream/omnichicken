/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: sperouz, bryao, nuttycream, yyyuquan
*
* Project:: Assignment 5 -  RGB Sensor
*
* File:: rgb.h
*
* Description:: This header file declares the functions and data structures
* for interfacing with the TCS34725 RGB Sensor with I2C. It defines 
* macros, constants, and prototypes needed for sensor initialization,
* reading raw color values, converting them to hexadecimal format, and
* determining the closest matching color name based on a set of colors.
*
* ***********************************************************************/
#ifndef RGB_H_
#define RGB_H_

#include <stdint.h>

#define TCS34725_ADDR 0x29
#define COMMAND_BIT 0x80
#define ENABLE_REG 0x00
#define ENABLE_PON 0x01
#define ENABLE_AEN 0x02
#define ATIME_REG 0x01
#define WTIME_REG 0x03
#define CONTROL_REG 0x0F
#define CDATAL 0x14

// we only care for red and green
#define NONE 0
#define RED 1
#define GREEN 2

// Raw RGB values
typedef struct {
    uint16_t clear;
    uint16_t red;
    uint16_t green;
    uint16_t blue;
} ColorData;

// Color name structure/container with the
// Confidence value calculated
typedef struct {
    // Name should not exceed 20-bytes
    char name[20];
    float confidence;
} ColorName;

// Helper structure for reference color values
typedef struct {
    char name[20];
    int r, g, b;
} ReferenceColor;

// Static global for reference colors, 16 [for now]
// [Can be made into a macro in the future]
extern const ReferenceColor referenceColors[];

// gets the detected color
// should only trigger when out of
// line no detect
int check_color();

void *detect_rgb(void *args);

// Helper function to set up I2C device with
// TCS34725 address
int setup_tcs34725();

// Reads raw RGB values into ColorData from
// the RGB sensor
int read_tcs34725_color(ColorData *data);

// Helper function to convert raw RGB values to hexadecimal
void tcs34725_to_hex(ColorData *data, char *hex);

// Terminates I2C device
int close_tcs34725();

// Helper function to convert the raw RGB into
// a readable format
ColorName get_color_name(ColorData *data);

#endif
