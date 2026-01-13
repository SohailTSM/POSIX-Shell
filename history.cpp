#include <iostream>
#include <string.h>
#include <vector>
#include <fcntl.h>
#include <unistd.h>
#include "headers/helper.h"

using namespace std;

vector<string> history;

void getHistory(vector<string> &history)
{
    history.clear();

    int fd = open("history.txt", O_RDONLY);
    if (fd == -1)
    {
        return;
    }

    char buffer[2000];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0)
    {
        buffer[bytesRead] = '\0';
    }

    string currentLine;
    for (ssize_t i = 0; i < bytesRead; i++)
    {
        char c = buffer[i];
        if (c == '\n')
        {
            history.push_back(currentLine);
            currentLine.clear();
        }
        else
            currentLine += c;
    }

    if (!currentLine.empty())
        history.push_back(currentLine);

    close(fd);
}

void saveHistory(vector<string> &history)
{
    string path = HOME + "/history.txt";
    int fd = open(path.c_str(), O_WRONLY | O_CREAT, 0644);

    for (auto &his : history)
    {
        write(fd, (his + "\n").c_str(), his.length() + 1);
    }
    close(fd);
}

void historyCommand(vector<string> &splittedCommands)
{
    if (splittedCommands.size() > 2)
    {
        cout << "Invalid arguments" << endl
             << flush;
        return;
    }
    if (splittedCommands.size() == 1)
    {
        for (auto &his : history)
        {
            cout << his << "\n"
                 << flush;
        }
    }
    int count = stoi(splittedCommands[1]);
    while (count > 0)
    {
        cout << history[history.size() - count] << "\n"
             << flush;
        count--;
    }
}