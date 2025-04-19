#**************************************************************
# Class:: CSC-615-01 Spring 2025
# Name:: Shoaib Perouz, Bryan Yao, John Carter, Yuquan Xu 
# Student ID:: 923674749, 922709642, 923104855, 920390312 
# Github Name:: sperouz, bryao, nuttycream, yyyuquan
#
# Project:: Final Project
#
# File:: Makefile
#
# Description:: Makefile for compiling the Final Project
#
#*************************************************************
# Makefile for Smart Robot Project

TARGET = robot_car
CC = gcc
CFLAGS = -Wall -lpigpio -lrt

SRCS = main.c robot.c motor_encoder.c
OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS) $(CFLAGS)

main.o: main.c robot.h motor_encoder.h
	$(CC) -c main.c

robot.o: robot.c robot.h
	$(CC) -c robot.c

motor_encoder.o: motor_encoder.c motor_encoder.h
	$(CC) -c motor_encoder.c

clean:
	rm -f *.o $(TARGET)
