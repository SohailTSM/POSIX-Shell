#include <iostream>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <termios.h>
#include <cctype>
#include <sys/ioctl.h>
#include <signal.h>
#include "headers/commandHandler.h"
#include "headers/history.h"
#include "headers/terminalHandler.h"
#include "headers/helper.h"
#include "headers/autocomplete.h"

using namespace std;

#define PATH_MAX 2048
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_RESET "\x1b[0m"
#define BOLD "\e[1m"
#define BOLD_RESET "\e[0m"

string prevCommand = "";

void sigint_handler(int signo)
{
    if (fg_pid > 0)
    {
        kill(-fg_pid, SIGINT); // forward Ctrl+C
        cout << endl
             << flush;
    }
}

void sigtstp_handler(int signo)
{
    if (fg_pid > 0)
    {
        kill(-fg_pid, SIGTSTP); // forward Ctrl+Z
    }
}

int main()
{

    signal(SIGINT, sigint_handler);
    signal(SIGTSTP, sigtstp_handler);

    // Save terminal state first
    tcgetattr(STDIN_FILENO, &orig_termios);

    // Ensure terminal restored on normal exit
    atexit(disableRawMode);

    enableRawMode(orig_termios);

    char host[256];
    gethostname(host, 256);

    clearTerminal(true);

    char *username = getenv("USER");

    char cwd[PATH_MAX];
    if (getcwd(cwd, PATH_MAX) == NULL)
    {
        perror("getcwd() error");
        return 1;
    }
    char homePath[PATH_MAX];
    strcpy(homePath, cwd);

    HOME = string(homePath);
    getHistory(history);
    int historyIndex = history.size();
    char lastKeyPressed = '\0';

    while (true)
    {
        int col = 1;
        char currPath[PATH_MAX];
        string path;
        if (getcwd(currPath, PATH_MAX) == NULL)
        {
            perror("getcwd() error");
            disableRawMode();
            return 1;
        }
        if (!strcmp(currPath, homePath))
            path = "~";
        else
            path = string(currPath);

        cout << ANSI_COLOR_GREEN << BOLD << username << "@" << host << ANSI_COLOR_RESET
             << ":" << ANSI_COLOR_BLUE << path << ANSI_COLOR_RESET << "> " << BOLD_RESET << flush;

        string written = string(username) + "@" + string(host) + ":" + path + "> ";
        col += written.length();
        col += prevCommand.length();
        col %= getTerminalWidth();

        string command = prevCommand;
        cout << command << flush;

        char c;
        while (true)
        {
            if (read(0, &c, 1) <= 0)
                break;

            if (c == 4) // CTRL + D
            {
                cout << endl
                     << flush;
                disableRawMode();
                saveHistory(history);
                exit(0);
            }
            else if (c == '\n')
            {
                cout << c << flush;

                // Handle history
                if ((int)history.size() >= 20 && (!history.size() || command != history[history.size() - 1]))
                    history.erase(history.begin());
                if ((int)command.length() > 0 && (!history.size() || command != history[history.size() - 1]))
                    history.push_back(command);
                historyIndex = history.size();

                // Restore terminal before running command
                tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);

                handleCommand(command);

                // Re-enable raw mode after command finishes
                enableRawMode(orig_termios);
                prevCommand = "";

                break;
            }
            else if (c == 127) // Backspace
            {
                if (!command.empty())
                {
                    command.pop_back();
                    handleBackspace(col);
                }
            }
            else if (c == '\t') // TAB
            {
                vector<string> splittedCommands = split(command);
                if (splittedCommands.size() == 1 && command[command.length() - 1] != ' ') // Command
                {
                    vector<string> matches = autocompleteCommands(trim(command));
                    if (matches.size() == 0)
                    {
                        continue;
                    }
                    else if (matches.size() == 1) // only one matching command
                    {
                        string temp = splittedCommands[0];
                        string toPrint = matches[0].substr(temp.size());
                        command += toPrint;
                        col += toPrint.length();
                        col %= getTerminalWidth();
                        cout << toPrint << flush;
                    }
                    else
                    {
                        if (lastKeyPressed == '\t')
                        {
                            prevCommand = command;
                            cout << endl
                                 << flush;
                            for (auto m : matches)
                            {
                                cout << m << endl
                                     << flush;
                            }
                            break;
                        }
                        else
                        {
                            string toPrint = getCommonSubstr(matches, splittedCommands[0]);
                            command += toPrint;
                            col += toPrint.length();
                            col %= getTerminalWidth();
                            cout << toPrint << flush;
                        }
                    }
                }
                else
                {
                    string prefix = "";
                    if (splittedCommands.size() > 1 && command[command.length() - 1] != ' ') // Files/Directories
                    {
                        prefix = splittedCommands[splittedCommands.size() - 1];
                    }
                    vector<string> matches = autocompleteFiles(prefix);
                    if (matches.size() == 0)
                    {
                        continue;
                    }
                    else if (matches.size() == 1)
                    {
                        // Find last '/' to separate directory and file prefix
                        size_t slashPos = prefix.find_last_of('/');
                        string filePrefix;

                        if (slashPos != string::npos)
                            filePrefix = prefix.substr(slashPos + 1); // part after last '/'
                        else
                            filePrefix = prefix;
                        string toPrint = matches[0].substr(filePrefix.size());
                        command += toPrint;
                        col += toPrint.length();
                        col %= getTerminalWidth();
                        cout << toPrint << flush;
                    }
                    else
                    {
                        if (lastKeyPressed == '\t')
                        {
                            prevCommand = command;
                            cout << endl
                                 << flush;
                            for (auto m : matches)
                            {
                                cout << m << endl
                                     << flush;
                            }
                            break;
                        }
                        else
                        {
                            string toPrint = getCommonSubstr(matches, prefix);
                            command += toPrint;
                            col += toPrint.length();
                            col %= getTerminalWidth();
                            cout << toPrint << flush;
                        }
                    }
                }
            }
            else if (c == '\x1b') // Escape character sequence 
            {
                prevCommand = "";
                char seq[2];
                if (read(STDIN_FILENO, &seq[0], 1) == 0)
                    continue;
                if (read(STDIN_FILENO, &seq[1], 1) == 0)
                    continue;

                if (seq[0] == '[')
                {
                    if (seq[1] == 'A') // up
                    {
                        if (history.size() < 1)
                            continue;
                        if (historyIndex > 0)
                            historyIndex--;
                        else
                            continue;
                        for (int i = 0; i < (int)command.length(); i++)
                        {
                            handleBackspace(col);
                        }
                        command = history[historyIndex];
                        col += command.length();
                        col %= getTerminalWidth();
                        cout << command << flush;
                    }
                    else if (seq[1] == 'B') // down
                    {
                        if (historyIndex < (int)history.size() - 1)
                            historyIndex++;
                        else
                            continue;
                        for (int i = 0; i < (int)command.length(); i++)
                        {
                            handleBackspace(col);
                        }
                        command = history[historyIndex];
                        col += command.length();
                        col %= getTerminalWidth();
                        cout << command << flush;
                    }
                }
            }
            else if (isprint(c))
            {
                cout << c << flush;
                command.push_back(c);
                col++;
                if (col > getTerminalWidth())
                {
                    col = 1;
                    cout << '\n'
                         << flush;
                    cout << "\x1b[" << 1 << "G" << flush;
                }
            }
            lastKeyPressed = c;
        }
    }

    disableRawMode();
    return 0;
}
