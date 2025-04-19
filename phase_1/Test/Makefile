CC=gcc
CFLAGS=-Wall -g
OBJ=main.o init.o control.o keyboard.o signal.o motor_encoder.o
LIBS=-lpigpio -lrt -lm

all: robot_car

robot_car: $(OBJ)
	$(CC) -o $@ $^ $(LIBS)

clean:
	rm -f *.o robot_car
