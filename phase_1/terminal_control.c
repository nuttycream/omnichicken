#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

static int tty_fd = -1;
static struct termios oldt;

void setupTerminal() {
    struct termios newt;
    tty_fd = open("/dev/tty", O_RDWR);
    if (tty_fd == -1) {
        perror("open /dev/tty failed");
        return;
    }
    tcgetattr(tty_fd, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(tty_fd, TCSANOW, &newt);
    fcntl(tty_fd, F_SETFL, O_NONBLOCK);
}

void cleanupTerminal() {
    if (tty_fd != -1) {
        tcsetattr(tty_fd, TCSANOW, &oldt);
        close(tty_fd);
    }
}

int getKeyPressed() {
    char c;
    if (tty_fd != -1 && read(tty_fd, &c, 1) > 0) {
        return (int)c;
    }
    return -1;
}
