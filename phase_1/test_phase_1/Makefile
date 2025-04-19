ROOTNAME = main

RUNOPTIONS =
REMOTE_HOST = pi70@raspberrypi70
REMOTE_DIR = ~/bot/

CC ?= gcc
CFLAGS = -Wall -g -I.
LIBS   = -lpthread -lpigpio -lm

DEPS =
ARCH = $(shell uname -m)

SRCS = main.c gpio.c rgb.c i2c.c motor.c motor_encoder.c pca.c terminal_control.c
OBJS = $(SRCS:.c=.o)

$(ROOTNAME): $(OBJS)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -f *.o $(ROOTNAME)

remote: $(ROOTNAME)
	rsync -az $(ROOTNAME) $(REMOTE_HOST):$(REMOTE_DIR)/

run: $(ROOTNAME)
	sudo ./$(ROOTNAME) $(RUNOPTIONS)

vrun: $(ROOTNAME)
	valgrind --leak-check=full --track-origins=yes ./$(ROOTNAME) $(RUNOPTIONS)

deploy:
	rsync -avz $(REMOTE_DIR) $(REMOTE_HOST):$(REMOTE_DIR)
