#include <iostream>
#include <vector>
#include <string>
#include <dirent.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <unistd.h>
#include <ctime>
#include <iomanip>
#include <getopt.h>
#include <algorithm>

using namespace std;

string formatPermissions(mode_t mode)
{
    string permissions;
    permissions += (S_ISDIR(mode)) ? 'd' : '-';
    permissions += (mode & S_IRUSR) ? 'r' : '-';
    permissions += (mode & S_IWUSR) ? 'w' : '-';
    permissions += (mode & S_IXUSR) ? 'x' : '-';
    permissions += (mode & S_IRGRP) ? 'r' : '-';
    permissions += (mode & S_IWGRP) ? 'w' : '-';
    permissions += (mode & S_IXGRP) ? 'x' : '-';
    permissions += (mode & S_IROTH) ? 'r' : '-';
    permissions += (mode & S_IWOTH) ? 'w' : '-';
    permissions += (mode & S_IXOTH) ? 'x' : '-';
    return permissions;
}

void printDirectory(const string &dirPath, bool showAll, bool longFormat)
{
    DIR *dir = opendir(dirPath.c_str());
    if (!dir)
    {
        perror(("ls: cannot access " + dirPath).c_str());
        return;
    }

    struct dirent *entry;
    vector<string> entries;

    // get entries
    while ((entry = readdir(dir)) != nullptr)
    {
        string name = entry->d_name;
        if (!showAll && name[0] == '.')
            continue;
        entries.push_back(name);
    }

    closedir(dir);
    sort(entries.begin(), entries.end());

    for (auto name : entries)
    {
        if (!longFormat)
        {
            cout << name << endl;
        }
        else
        {
            string fullPath = dirPath + "/" + name;
            struct stat st;
            if (stat(fullPath.c_str(), &st) != 0)
            {
                perror("stat failed");
                continue;
            }

            string permissions = formatPermissions(st.st_mode);
            int links = st.st_nlink;
            struct passwd *pw = getpwuid(st.st_uid);
            struct group *gr = getgrgid(st.st_gid);
            string owner = pw ? pw->pw_name : to_string(st.st_uid);
            string group = gr ? gr->gr_name : to_string(st.st_gid);
            off_t size = st.st_size;

            char timebuf[80];
            struct tm *timeinfo = localtime(&st.st_mtime);
            strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", timeinfo);

            cout << permissions << " " << links << " " << owner << " " << group
                 << " " << setw(8) << size << " " << timebuf << " " << name << endl;
        }
    }
}

void lsCommand(vector<string> &splittedCommand)
{
    int opt;
    bool showAll = false;
    bool longFormat = false;

    // Convert vector<string> to char* array for getopt
    vector<char *> commandArr;
    for (auto &arg : splittedCommand)
        commandArr.push_back((char *)arg.c_str());
    commandArr.push_back(nullptr);

    // Reset getopt state
    optind = 1;

    while ((opt = getopt(commandArr.size() - 1, commandArr.data(), "al")) != -1)
    {
        switch (opt)
        {
        case 'a':
            showAll = true;
            break;
        case 'l':
            longFormat = true;
            break;
        default:
            break;
        }
    }

    // Remaining arguments are directories
    vector<string> dirs;
    for (int i = optind; i < (int)commandArr.size() - 1; i++)
    {
        dirs.push_back(commandArr[i]);
    }

    if (dirs.empty())
        dirs.push_back("."); // default directory

    char *home = getenv("HOME");
    for (auto &dir : dirs)
    {
        if (dir == "~")
            dir = home ? home : ".";
    }

    for (size_t i = 0; i < dirs.size(); i++)
    {
        if (dirs.size() > 1)
            cout << dirs[i] << ":" << endl;
        printDirectory(dirs[i], showAll, longFormat);
        if (i != dirs.size() - 1)
            cout << endl;
    }
}
