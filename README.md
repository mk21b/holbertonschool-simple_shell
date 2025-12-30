# Simple Shell - [C#28] SEIP

## Description
This is a simple UNIX command interpreter developed as part of the Software Engineering Internship Program. It mimics the basic functionality of the `/bin/sh` shell.

## Features
* Displays a prompt and waits for the user to type a command.
* Handles commands with arguments.
* Searches for executables in the `PATH`.
* Implements built-in commands: `exit` and `env`.
* Handles the "end of file" (Ctrl+D) condition.
* Works in both interactive and non-interactive modes.

## Compilation
The shell is compiled using the following command:
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
