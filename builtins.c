#include "shell.h"

/**
 * check_builtins - Checks if command is a builtin
 * @args: The arguments
 * @line: The original input line
 * Return: 1 if builtin executed, 0 otherwise
 */
int check_builtins(char **args, char *line)
{
	if (strcmp(args[0], "exit") == 0)
	{
		free(args);
		free(line);
		exit(0);
	}
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		return (1);
	}
	return (0);
}

/**
 * print_env - Prints the environment variables
 */
void print_env(void)
{
	int i = 0;

	while (environ[i])
	{
		printf("%s\n", environ[i]);
		i++;
	}
}
