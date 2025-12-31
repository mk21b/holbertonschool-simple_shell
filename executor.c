#include "shell.h"

/**
 * execute_args - Fork and execute a command
 * @args: Arguments
 * @argv: Main argument vector
 * @idx: Command index
 * Return: Exit status (127 if not found)
 */
int execute_args(char **args, char **argv, int idx)
{
	char *command_path;
	pid_t pid;
	int status;

	command_path = get_path(args[0]);
	if (command_path == NULL)
	{
		/* Use fprintf to match exact error output format */
		fprintf(stderr, "%s: %d: %s: not found\n", argv[0], idx, args[0]);
		return (127);
	}

	/* Requirement: fork must not be called if command doesn't exist */
	pid = fork();
	if (pid == 0)
	{
		if (execve(command_path, args, environ) == -1)
		{
			perror("Error");
			free(command_path);
			exit(EXIT_FAILURE);
		}
	}
	else if (pid < 0)
	{
		perror("Error");
		free(command_path);
	}
	else
	{
		waitpid(pid, &status, 0);
		free(command_path);
		/* Return the actual exit status of the child process */
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
	}
	return (0);
}
