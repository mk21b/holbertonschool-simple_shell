#include "shell.h"

/**
 * main - Entry point for the simple shell
 * @ac: Argument count
 * @av: Argument vector
 * Return: Exit status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char **args = NULL;
	int status = 0, idx = 0;
	(void)ac;

	while (1)
	{
		idx++;
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);

		line = read_line();
		if (line == NULL) /* Handles Ctrl+D / EOF */
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			free(line);
			exit(status);
		}

		args = split_line(line);
		if (args == NULL || args[0] == NULL)
		{
			free(line);
			free(args);
			continue;
		}

		if (strcmp(args[0], "exit") == 0)
		{
			free(line);
			free(args);
			exit(status);
		}
		else if (strcmp(args[0], "env") == 0)
		{
			print_env();
			status = 0;
		}
		else
		{
			/* Store the status returned by execute_args */
			status = execute_args(args, av, idx);
		}
		free(line);
		free(args);
	}
	return (status);
}
