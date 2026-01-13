#include <unistd.h>
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

string prevDir = ""; // to handle "cd -"

void cdCommand(vector<string> &splittedCommands)
{
    string targetDir;

    if (splittedCommands.size() > 2)
    {
        cerr << "Invalid arguments" << endl;
        return;
    }

    if (splittedCommands.size() == 1 || splittedCommands[1] == "~")
    {
        // cd OR cd ~
        char *home = getenv("HOME");
        if (home)
            targetDir = home;
        else
            targetDir = "/";
    }
    else if (splittedCommands[1] == "-")
    {
        // cd -
        if (prevDir.empty())
        {
            cerr << "OLDPWD not set" << endl;
            return;
        }
        targetDir = prevDir;
    }
    else
    {
        // cd ., cd .., or any path
        targetDir = splittedCommands[1];
    }

    // store current directory before changing
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) == nullptr)
    {
        perror("getcwd");
        return;
    }

    if (chdir(targetDir.c_str()) != 0)
    {
        perror("cd");
    }
    else
    {
        prevDir = cwd; // update old dir

        // Only print path if cd -
        if (splittedCommands.size() > 1 && splittedCommands[1] == "-")
        {
            if (getcwd(cwd, sizeof(cwd)) != nullptr)
            {
                cout << cwd << endl;
            }
        }
    }
}

void pwdCommand()
{
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != nullptr)
    {
        cout << cwd << endl;
    }
    else
    {
        perror("pwd");
    }
}
