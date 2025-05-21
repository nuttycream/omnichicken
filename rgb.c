/* *************************************************************************
* Class:: CSC-615-01 Spring 2025
* Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
* Student ID:: 923674749, 922709642, 923104855, 920390312 
* Github Name:: sperouz, bryao, nuttycream, yyyuquan
*
* Project:: Assignment 5 -  RGB Sensor
*
* File:: rgb.c
*
* Description:: This implements functions for interfacing with the
* TCS34725 RGB Sensor with I2C. It includes sensor initialization,
* reading raw color values, converting RGB values to hexadecimal,
* and finding the closest matching color name based on a predefined
* table.
*
* ***********************************************************************/
#include "rgb.h"
#include "gpio.h"
#include "i2c.h"
#include "sig.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Predefined reference colors for matching sensor readings
const ReferenceColor referenceColors[] = {
    {"Black", 0, 0, 0},       {"White", 255, 255, 255}, {"Red", 255, 0, 0},
    {"Blue", 0, 0, 255},      {"Green", 0, 255, 0},     {"Yellow", 255, 255, 0},
    {"Cyan", 0, 255, 255},    {"Pink", 255, 192, 203},  {"Purple", 128, 0, 128},
    {"Gray", 128, 128, 128},  {"Orange", 255, 165, 0},  {"Brown", 139, 69, 19},
    {"Maroon", 128, 0, 0},    {"Lime", 191, 255, 0},    {"Navy", 0, 0, 128},
    {"Magenta", 255, 0, 255},
};

int check_color() {
    ColorData color;

    // gonna temporarily setup the rgb sensor
    // for this instance
    if (setup_tcs34725() < 0) {
        fprintf(stderr, "error: failed to setup rgb sensors\n");
        return NONE;
    }

    if (read_tcs34725_color(&color) != 0) {
        printf("error: somehow failed to read color\n");
        close_tcs34725();
        return NONE;
    }

    close_tcs34725();

    // we only care for red and green tape
    int r = color.red > 255 ? 255 : color.red;
    int g = color.green > 255 ? 255 : color.green;
    int b = color.blue > 255 ? 255 : color.blue;

    // if red is greater than
    // green values, needs to check
    if (r > g * 1.5 && g > 100) {
        return RED;
    }

    /*
    if (g > r * 1.5 && r > 100) {
        return GREEN;
    }
    */

    char hex[8];
    tcs34725_to_hex(&color, hex);
    printf("%s\n", hex);
    if (strcmp("8AB188", hex) == 0) {
        printf("%s\n", hex);
        return GREEN;
    } else if (strcmp("9EC79D", hex) == 0) {
        printf("%s\n", hex);
        return GREEN;
    } else if (strcmp("B6FFEE", hex) == 0) {
        printf("%s\n", hex);
        return GREEN;
    } else if (strcmp("CFFFFF", hex) == 0) {
        printf("%s\n", hex);
        return GREEN;
    } else {
        return NONE;
    }

    // reaches here if we're out of bounds (gray/white)
    return NONE;
}

// gonna be unused for now
// since i2c address requires
// a likely mutex which will add
// overhead when we're rapidly switching
void *detect_rgb(void *args) {
    // detect rgb code here
    // Main loop
    // Continuously read sensor data until an interrupt
    while (keep_running) {
        return NULL;

        // unreached
        ColorData color;

        // Reads the color data from sensor
        if (read_tcs34725_color(&color) != 0) {
            printf("error: somehow failed to read color\n");
            continue;
        }

        // Convert raw RGB values to hexadecimal color code
        char hex[8];
        tcs34725_to_hex(&color, hex);
        // Determine the closest color name based on the reading
        ColorName color_name = get_color_name(&color);

        // Limit RGB values to 255
        int r = color.red > 255 ? 255 : color.red;
        int g = color.green > 255 ? 255 : color.green;
        int b = color.blue > 255 ? 255 : color.blue;

        // Clear Terminal and displays a block with the sensor color
        printf("\e[1;1H\e[2J");
        printf("\033[48;2;%d;%d;%dm", r, g, b);
        printf(" Color Block ");
        printf("\033[0m\n");

        // Display color values and matching color info
        printf("RGB Hex: #%s\n", hex);
        printf("Detected Color: %s (%.1f%% confidence)\n", color_name.name,
               color_name.confidence * 100);
        printf("Raw RGB: R=%d G=%d B=%d\n\n", color.red, color.green,
               color.blue);
        fflush(stdout);

        // 50ms delay
        usleep(50000);
    }

    return NULL;
}

// Initializes the TCS34725 RGB Sensor
int setup_tcs34725() {
    if (I2C_begin("/dev/i2c-1") < 0) {
        printf("error: failed to initialize I2C\n");
        return -1;
    }

    if (I2C_setSlaveAddress(TCS34725_ADDR) < 0) {
        printf("error: failed to set slave address\n");
        return -1;
    }

    // Power on the sensor
    char enable_cmd[2] = {COMMAND_BIT | ENABLE_REG, ENABLE_PON};
    if (I2C_write(enable_cmd, 2) < 0) {
        printf("error: failed to enable power\n");
        return -1;
    }

    usleep(3000);

    // Enable the RGBC
    enable_cmd[1] = ENABLE_PON | ENABLE_AEN;
    if (I2C_write(enable_cmd, 2) < 0) {
        printf("error: failed to enable RGBC\n");
        return -1;
    }

    // Set sensor integration time
    char atime_cmd[2] = {COMMAND_BIT | ATIME_REG, 0x00};
    if (I2C_write(atime_cmd, 2) < 0) {
        printf("error: failed to set integration time\n");
        return -1;
    }

    // Set sensor wait time
    char wtime_cmd[2] = {COMMAND_BIT | WTIME_REG, 0xFF};
    if (I2C_write(wtime_cmd, 2) < 0) {
        printf("error: failed to set wait time\n");
        return -1;
    }

    // Set sensor gain
    char control_cmd[2] = {COMMAND_BIT | CONTROL_REG, 0x00};
    if (I2C_write(control_cmd, 2) < 0) {
        printf("error: failed to set gain\n");
        return -1;
    }

    return 0;
}

// Sends raw color data from TCS34725 sensor
int read_tcs34725_color(ColorData *data) {
    char buffer[8];

    if (I2C_setSlaveAddress(TCS34725_ADDR) < 0) {
        printf("error: failed to set slave address\n");
        return -1;
    }

    if (I2C_read(COMMAND_BIT | CDATAL, buffer, 8) < 0) {
        printf("error: failed to read color data\n");
        return -1;
    }

    // Combine bytes to form 16-bit values [little-endian]
    data->clear = (buffer[1] << 8) | buffer[0];
    data->red = (buffer[3] << 8) | buffer[2];
    data->green = (buffer[5] << 8) | buffer[4];
    data->blue = (buffer[7] << 8) | buffer[6];

    return 0;
}

// Turns raw RGB values into hexadecimal string
void tcs34725_to_hex(ColorData *data, char *hex) {

    int r = data->red > 255 ? 255 : data->red;
    int g = data->green > 255 ? 255 : data->green;
    int b = data->blue > 255 ? 255 : data->blue;

    snprintf(hex, 8, "%02X%02X%02X", r, g, b);
}

// Terminates I2C communication with the TCS34725 sensor
int close_tcs34725() {
    if (I2C_end() < 0) {
        printf("error: fatal failed to i2c end\n");
        return -1;
    }

    return 0;
}

// Determines the closest matching color name
// for the sensor data
ColorName get_color_name(ColorData *data) {
    int r = data->red > 255 ? 255 : data->red;
    int g = data->green > 255 ? 255 : data->green;
    int b = data->blue > 255 ? 255 : data->blue;

    float minDistance = INFINITY;
    const char *closest = "Unknown";

    // Compare sensor values against each reference color
    for (size_t i = 0; i < sizeof(referenceColors) / sizeof(ReferenceColor);
         i++) {
        float dist = sqrt(pow(r - referenceColors[i].r, 2) +
                          pow(g - referenceColors[i].g, 2) +
                          pow(b - referenceColors[i].b, 2));
        if (dist < minDistance) {
            minDistance = dist;
            closest = referenceColors[i].name;
        }
    }

    ColorName result;

    // Copy the closest color name
    strncpy(result.name, closest, sizeof(result.name) - 1);
    result.name[sizeof(result.name) - 1] = '\0';

    // Calculate a confidence value based on the distance
    result.confidence = 1.0f - (minDistance / (sqrt(3) * 255));
    if (result.confidence < 0)
        result.confidence = 0;

    return result;
}
