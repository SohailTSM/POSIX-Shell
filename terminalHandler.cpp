#include <termios.h>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>

termios orig_termios;

void enableRawMode(termios &orig_termios)
{
    termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO); // no canonical mode, no echo
    raw.c_lflag &= ~(ISIG);          // disable signals
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disableEcho()
{
    termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void clearTerminal(bool home)
{
    const char *clearAndMoveToHome = "\x1b[H\x1b[2J\x1b[3J"; // HOME - CLEAR - CLEAR SCROLL
    const char *clear = "\x1b[2J\x1b[3J";
    if (home)
        write(1, clearAndMoveToHome, strlen(clearAndMoveToHome));
    else
        write(1, clear, strlen(clear));
}

unsigned short getTerminalWidth()
{
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_col;
}