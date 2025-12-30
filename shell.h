#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <errno.h>

extern char **environ;

/* function prototypes */
char *read_line(void);
char **split_line(char *line);
int execute_args(char **args, char **argv, int idx);
char *get_path(char *command);
char *get_env(char *name);
int check_builtins(char **args, char *line);
void print_env(void);

#endif
