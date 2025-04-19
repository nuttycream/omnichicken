#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include "keyboard.h"

char get_keypress() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    term.c_cc[VMIN] = 0;
    term.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);

    int tty_fd = open("/dev/tty", O_RDONLY | O_NONBLOCK);
    char ch = 0;
    if (tty_fd != -1) {
        read(tty_fd, &ch, 1);
        close(tty_fd);
    }
    return ch;
}
