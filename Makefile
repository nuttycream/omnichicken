ROOTNAME=main

# RUNOPTIONS
RUNOPTIONS=

REMOTE_HOST=pi08@192.168.68.68
#REMOTE_HOST=pi08@raspberrypi08
REMOTE_DIR=~/bot/

ifdef TARGET_CC
  CC=$(TARGET_CC)
else
  CC=gcc
endif
CFLAGS= -Wall -g -I. -static
# To add libraries, add "-l <libname>", for multiple repeat prior for each lib.
LIBS = -l pthread -lm

DEPS = 
ARCH = $(shell uname -m)

ADDOBJ = gpio.o rgb.o i2c.o motor.o motor_encoder.o

OBJ = $(ROOTNAME).o $(ADDOBJ)

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

$(ROOTNAME): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)  $(LIBS)

clean:
	rm $(ROOTNAME).o $(ROOTNAME) $(ADDOBJ) 

remote: $(ROOTNAME)
	rsync -az $(ROOTNAME) $(REMOTE_HOST):$(REMOTE_DIR)/

run: $(ROOTNAME)
	sudo ./$(ROOTNAME) $(RUNOPTIONS)

vrun: $(ROOTNAME)
	valgrind --leak-check=full --track-origins=yes ./$(ROOTNAME) $(RUNOPTIONS) 


