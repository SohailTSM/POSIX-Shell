#include <iostream>
#include <string.h>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h> // for open()
#include "headers/echoHandler.h"
#include "headers/lsHandler.h"
#include "headers/cdHandler.h"
#include "headers/history.h"
#include "headers/search.h"
#include "headers/pinfoHandler.h"
#include "headers/helper.h"
#include "headers/terminalHandler.h"

using namespace std;

void handleCommand(string &inputCommand);
void runCommand(vector<string> &splittedCommands, string &command);
void unhandledCommand(vector<string> splittedCommands);
void applyRedirection(vector<string> &splittedCommands);

void handleCommand(string &inputCommand)
{
    vector<string> commands;
    // split on ;
    char buffer[inputCommand.size() + 1];
    strcpy(buffer, inputCommand.c_str());

    char *saveptr;
    char *token = strtok_r(buffer, ";", &saveptr);

    while (token != nullptr)
    {
        commands.push_back(trim(token));
        token = strtok_r(NULL, ";", &saveptr);
    }

    for (string command : commands)
    {
        bool runInBackground = false;

        // check background
        if (!command.empty() && command.back() == '&')
        {
            runInBackground = true;
            command.pop_back();
            command = trim(command);
        }

        // split on |
        vector<string> pipedCommands;
        char buf[command.size() + 1];
        strcpy(buf, command.c_str());

        char *saveptr2;
        char *token2 = strtok_r(buf, "|", &saveptr2);
        while (token2 != nullptr)
        {
            pipedCommands.push_back(trim(token2));
            token2 = strtok_r(NULL, "|", &saveptr2);
        }

        int n = pipedCommands.size();

        // Handle cd and pinfo before child creation
        if (n == 1)
        {
            vector<string> splittedCommands = split(pipedCommands[0]);

            if (!splittedCommands.empty())
            {
                if (splittedCommands[0] == "cd")
                {
                    cdCommand(splittedCommands);
                    continue;
                }
                else if (splittedCommands[0] == "pinfo")
                {
                    pinfo(splittedCommands);
                    continue;
                }
            }
        }

        int prev_fd = -1;
        int saved_stdin = dup(STDIN_FILENO);
        int saved_stdout = dup(STDOUT_FILENO);
        pid_t firstChildPid = -1;

        for (int i = 0; i < n; i++)
        {
            vector<string> splittedCommands = split(pipedCommands[i]);

            int fd[2];
            if (i < n - 1)
                pipe(fd);

            pid_t pid = fork();
            if (pid == 0)
            {

                if (prev_fd != -1)
                {
                    dup2(prev_fd, STDIN_FILENO);
                    close(prev_fd);
                }
                if (i < n - 1)
                {
                    dup2(fd[1], STDOUT_FILENO);
                    close(fd[0]);
                    close(fd[1]);
                }

                applyRedirection(splittedCommands);
                runCommand(splittedCommands, pipedCommands[i]);
                exit(0);
            }

            if (i == 0)
                firstChildPid = pid;
            if (prev_fd != -1)
                close(prev_fd);
            if (i < n - 1)
            {
                close(fd[1]);
                prev_fd = fd[0];
            }
        }

        if (runInBackground)
            cout << "[Running in background] PID: " << firstChildPid << endl;
        else
        {
            for (int i = 0; i < n; i++)
            {
                int status;
                pid_t pid = waitpid(-1, &status, WUNTRACED);

                if (pid > 0)
                {
                    if (WIFSTOPPED(status))
                    {
                        printf("[%d] stopped\n", pid);
                    }
                }
            }
        }

        dup2(saved_stdin, STDIN_FILENO);
        dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdin);
        close(saved_stdout);
    }
}

void runCommand(vector<string> &splittedCommands, string &command)
{
    if (splittedCommands.empty())
        return;

    else if (splittedCommands[0] == "echo")
        echo(command);

    else if (splittedCommands[0] == "ls")
        lsCommand(splittedCommands);

    else if (splittedCommands[0] == "pwd")
        pwdCommand();

    else if (splittedCommands[0] == "history")
        historyCommand(splittedCommands);

    else if (splittedCommands[0] == "search")
        search(splittedCommands);

    else
        unhandledCommand(splittedCommands);
}

void unhandledCommand(vector<string> splittedCommands)
{
    // Strip surrounding quotes from each argument
    for (auto &split : splittedCommands)
    {
        if (!split.empty() && ((split.front() == '"' && split.back() == '"') ||
                               (split.front() == '\'' && split.back() == '\'')))
        {
            split = split.substr(1, split.size() - 2);
        }
    }

    vector<char *> arr;
    for (auto &split : splittedCommands)
        arr.push_back((char *)split.c_str());
    arr.push_back(nullptr);
    execvp(arr[0], arr.data());
    perror("execvp failed");
    exit(1);
}

void applyRedirection(vector<string> &splittedCommands)
{
    vector<string> updatedCommands;
    for (size_t i = 0; i < splittedCommands.size(); i++)
    {
        if (splittedCommands[i] == "<" && i + 1 < splittedCommands.size())
        {
            int fd = open(splittedCommands[i + 1].c_str(), O_RDONLY);
            if (fd < 0)
            {
                perror("open for input");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
            i++;
        }
        else if (splittedCommands[i] == ">" && i + 1 < splittedCommands.size())
        {
            int fd = open(splittedCommands[i + 1].c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror("open for output");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            i++;
        }
        else if (splittedCommands[i] == ">>" && i + 1 < splittedCommands.size())
        {
            int fd = open(splittedCommands[i + 1].c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0)
            {
                perror("open for append");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            i++;
        }
        else
        {
            updatedCommands.push_back(splittedCommands[i]);
        }
    }
    splittedCommands = updatedCommands;
}
