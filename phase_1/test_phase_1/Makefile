ROOTNAME = main

# Run options for local execution
RUNOPTIONS =

# Remote deployment settings
REMOTE_HOST = pi70@raspberrypi70
REMOTE_DIR = ~/bot/

# Compiler
CC = $(TARGET_CC) 
ifeq ($(CC),)
  CC = gcc
endif

# Compiler and linker flags
CFLAGS = -Wall -g -I.
LIBS   = -lpthread -lpigpio -lm

# Dependencies
DEPS = 
ARCH = $(shell uname -m)

# Source files
SRCS = main.c gpio.c rgb.c i2c.c motor.c motor_encoder.c pca.c terminal_control.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default build target
$(ROOTNAME): $(OBJS)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

# Pattern rule for building .o from .c
%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

# Clean build artifacts
clean:
	rm -f *.o $(ROOTNAME)

# Remote deploy to Raspberry Pi
remote: $(ROOTNAME)
	rsync -az $(ROOTNAME) $(REMOTE_HOST):$(REMOTE_DIR)/

# Local run with sudo
run: $(ROOTNAME)
	sudo ./$(ROOTNAME) $(RUNOPTIONS)

# Valgrind run (for memory debugging)
vrun: $(ROOTNAME)
	valgrind --leak-check=full --track-origins=yes ./$(ROOTNAME) $(RUNOPTIONS)

# Deploy entire project folder to remote host
deploy:
	rsync -avz $(REMOTE_DIR) $(REMOTE_HOST):$(REMOTE_DIR)
