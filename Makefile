ROOTNAME=main

# RUNOPTIONS
RUNOPTIONS=

REMOTE_HOST=pi70@raspberrypi70
#REMOTE_HOST=pi08@192.168.68.70
REMOTE_DIR=~/bot/

ifdef TARGET_CC
  CC=$(TARGET_CC)
else
  CC=gcc
endif
CFLAGS= -Wall -g -I.
# To add libraries, add "-l <libname>", for multiple repeat prior for each lib.
LIBS = -l pthread -lpigpio -lm 

DEPS = 
ARCH = $(shell uname -m)

ADDOBJ = gpio.o rgb.o i2c.o motor.o motor_encoder.o pca.o obstacle.o sig.o ipc.o term.o line.o physics.o wander.o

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

deploy:
	rsync -avz --exclude='.git/' ./ $(REMOTE_HOST):$(REMOTE_DIR)

