#ifndef TERMINALHANDLER_H
#define TERMINALHANDLER_H

#include <string>
#include <termios.h>

using namespace std;

extern termios orig_termios;

void enableRawMode(termios &orig_termios);
void disableRawMode();
void clearTerminal(bool home);
unsigned short getTerminalWidth();
void disableEcho();

#endif