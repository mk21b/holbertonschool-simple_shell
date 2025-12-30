#include "shell.h"

/**
 * main - Entry point for the simple shell
 * @ac: Argument count
 * @av: Argument vector
 * Return: 0 on success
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
		if (line == NULL)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			return (0);
		}

		args = split_line(line);
		if (args == NULL)
		{
			free(line);
			continue;
		}
		if (args[0] == NULL)
		{
			free(args);
			free(line);
			continue;
		}

		if (check_builtins(args, line) == 0)
			status = execute_args(args, av, idx);

		free(line);
		free(args);
	}
	return (status);
}
