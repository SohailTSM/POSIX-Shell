#include <iostream>
#include <string>
#include <vector>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
using namespace std;

bool searchRecursive(const string &dir, const string &target)
{
    DIR *dp = opendir(dir.c_str());
    if (!dp)
        return false;

    struct dirent *entry;
    while ((entry = readdir(dp)) != NULL)
    {
        string name = entry->d_name;

        if (name == "." || name == "..")
            continue;

        if (name == target)
        {
            closedir(dp);
            return true;
        }

        string fullPath = dir + "/" + name;

        struct stat st;
        if (stat(fullPath.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
        {
            if (searchRecursive(fullPath, target))
            {
                closedir(dp);
                return true;
            }
        }
    }

    closedir(dp);
    return false;
}

void search(vector<string> &splittedCommands)
{

    if (splittedCommands.size() > 2)
    {
        cerr << "Invalid arguments" << endl;
        return;
    }

    char cwd[4096];
    getcwd(cwd, sizeof(cwd));
    bool result = searchRecursive(cwd, splittedCommands[1]);
    cout << ((result) ? "True" : "False") << endl
         << flush;
}