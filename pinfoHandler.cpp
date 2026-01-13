#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <vector>
#include <iostream>

using namespace std;

void pinfo(vector<string> &splittedCommands)
{
    pid_t pid;

    if (splittedCommands.size() > 2)
    {
        cerr << "Invalid arguments" << endl;
        return;
    }

    if (splittedCommands.size() == 1)
        pid = getpid();
    else
        pid = stoi(splittedCommands[1]);

    char path[PATH_MAX];
    FILE *fp;

    // /proc/[pid]/stat
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    fp = fopen(path, "r");
    if (!fp)
    {
        perror("pinfo: cannot open stat file");
        return;
    }

    int pidVal;
    char comm[256], state;
    unsigned long vmem;
    long dummy;

    /*
     * Fields in /proc/[pid]/stat:
     * 1: pid
     * 2: comm
     * 3: state
     * ...
     * 23: vsize (virtual memory)
     */
    fscanf(fp, "%d %s %c", &pidVal, comm, &state);

    // skip until 23rd field
    for (int i = 4; i <= 22; i++)
    {
        fscanf(fp, "%ld", &dummy);
    }
    fscanf(fp, "%lu", &vmem);

    fclose(fp);

    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    char exePath[PATH_MAX];
    ssize_t len = readlink(path, exePath, sizeof(exePath) - 1);
    if (len != -1)
    {
        exePath[len] = '\0';
    }
    else
    {
        strcpy(exePath, "N/A");
    }

    printf("pid -- %d\n", pidVal);
    printf("Process Status -- %c\n", state);
    printf("memory -- %lu\n", vmem);
    printf("Executable Path -- %s\n", exePath);
}
