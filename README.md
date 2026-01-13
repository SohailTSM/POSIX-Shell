# POSIX Shell

This is a custom POSIX-compliant shell implementation written in C++. It provides a command-line interface with support for built-in commands (cd, ls, echo, pinfo, search), command history navigation, tab-based autocomplete, I/O redirection, command piping, and both foreground and background process execution. The shell operates in raw terminal mode to handle special key inputs and provide an interactive user experience.

## Compilation

make

## Execution

./shell

## Directory structure

- makefile
- headers/
- autocomplete.cpp
- cdHandler.cpp
- commandHandler.cpp
- echoHandler.cpp
- helper.cpp
- history.cpp
- lsHandler.cpp
- main.cpp
- pinfoHandler.cpp
- searchHandler.cpp
- terminalHandler.cpp
- readme.MD

## Contents of files

### makefile

Script to compile the files is stored in the makefile, so that it is easier to compile multiple files efficiently with only one command.

### headers/

This folder contains the header files containing declarations of functions and variables

### autocomplete.cpp

This file holds the logic for autocompletion of command/directory/files when pressed tab while giving command, If we are typing the first word then it looks in PATH folders for the command and give the matching command and if we are typing the word other than first then it looks in the prefix(typed in terminal if not then .) directory for files/directory and give the matching file/directory.

### cdHandler.cpp

This file holds the logic to change directory using chdir() and moves the directory pointer to given directory. It also contains the logic for pwd implemented using getcwd()

### commandHandler.cpp

This file holds the main logic of the program, Here we split the command into parts on ";, |" run the individual commands as child process if required. Here only we decide which handler to call based on the given command and handle I/O redirections and foreground and background process. We change the fd of STDIN and STDOUT to handle I/O redirection and piped commands.

### echoHandler.cpp

Here the logic of echo is stored, we preserve the spaces inside " and ' and rest we trim as suggested in the assignment.

### helper.cpp

This file holds some helper functions like split, trim, handle backspaces in terminal and getting common substring for autocomplete etc.
In split/trim we separate based on ' ' i.e. empty space but if the empty space is inside " or ' we separate based on " or '.

### history.cpp

This file holds the logic for history, we create and use the file named history.txt to store and retrive the history. Whenever the program is loaded we fetch the history and whenever the program is terminated the we again store the history in the file.

### lsHandler.cpp

This file holds the logic for ls, we get the options from the given command using getopt() and based on that options we print the output for every directory provided on command. If none is provided then we just assume ~(home).

### main.cpp

This file holds the starting logic and program flow control, Here we are dealing with what to do with every key press when the terminal is in raw mode, handling backspaces, tracking col postion on terminal for effective echoing of typed characters, managing history, showing history when pressed UP and DOWN, autocomplete on tab.

### pinfoHandler.cpp

This file holds the logic for pinfo, we use the /proc folder for the information about the processes. We extract process info from /proc/[PID]/stat and parse that info to get required data to print.

### searchHandler.cpp

This file holds the logic for search command, here we recursively search for the target file/directory name in the current directory and return True if present and False if not.

### terminalHandler.cpp

This file holds the logic for handeling the behaviour of terminal, We switch the terminal from cooked mode to raw mode using terminos to handle the key presses like tab, UP_ARROW and DOWN_ARROW and also disable signal for parent process.

### readme.MD

contains instruction and overview of the program.
