#include "shell.h"

/**
 * execute_args - Fork and execute a command
 * @args: Arguments
 * @argv: Main argument vector
 * @idx: Command index
 * Return: Status
 */
int execute_args(char **args, char **argv, int idx)
{
	pid_t pid;
	int status;
	char *command_path;

	command_path = get_path(args[0]);
	if (command_path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", argv[0], idx, args[0]);
		return (127);
	}

	pid = fork();
	if (pid == 0)
	{
		if (execve(command_path, args, environ) == -1)
			perror("Error");
		exit(EXIT_FAILURE);
	}
	else if (pid < 0)
	{
		perror("Error");
	}
	else
	{
		wait(&status);
	}

	free(command_path);
	return (0);
}
