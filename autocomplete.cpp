#include <unistd.h>
#include <dirent.h>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib> // for getenv
#include <sys/stat.h>
#include <set>

using namespace std;

vector<string> autocompleteCommands(string prefix)
{
    vector<string> matches;
    const char *pathEnv = getenv("PATH");
    if (!pathEnv)
        return matches;

    // Copy PATH string since strtok modifies it
    char *pathCopy = strdup(pathEnv);
    char *saveptr;
    char *token = strtok_r(pathCopy, ":", &saveptr);

    while (token != nullptr)
    {
        DIR *dir = opendir(token);
        if (dir)
        {
            struct dirent *entry;
            while ((entry = readdir(dir)) != nullptr)
            {
                if (strncmp(entry->d_name, prefix.c_str(), prefix.size()) == 0)
                {
                    matches.push_back(entry->d_name);
                }
            }
            closedir(dir);
        }
        token = strtok_r(nullptr, ":", &saveptr);
    }

    set<string> s(matches.begin(), matches.end());
    matches.assign(s.begin(), s.end());

    free(pathCopy);
    return matches;
}

vector<string> autocompleteFiles(string prefix)
{
    vector<string> matches;

    // Find last '/' to separate directory and file prefix
    size_t slashPos = prefix.find_last_of('/');
    string dirPath;
    string filePrefix;

    if (slashPos != string::npos)
    {
        dirPath = prefix.substr(0, slashPos + 1); // directory (with '/')
        filePrefix = prefix.substr(slashPos + 1); // part after last '/'
    }
    else
    {
        dirPath = "./"; // current directory
        filePrefix = prefix;
    }

    DIR *dir = opendir(dirPath.c_str());
    if (!dir)
        return matches;

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr)
    {
        const char *name = entry->d_name;

        // skip "." and ".."
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;

        // check if starts with filePrefix using strncmp
        if (strncmp(name, filePrefix.c_str(), filePrefix.size()) == 0)
        {
            string fullPath = dirPath + name;

            struct stat st;
            if (stat(fullPath.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
            {
                matches.push_back(string(name) + "/");
            }
            else
            {
                matches.push_back(name);
            }
        }
    }

    set<string> s(matches.begin(), matches.end());
    matches.assign(s.begin(), s.end());

    closedir(dir);
    return matches;
}