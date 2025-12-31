#include "shell.h"

/**
 * get_env - Gets the value of an environment variable
 * @name: Name of the variable
 * Return: The value string or NULL
 */
char *get_env(char *name)
{
	int i = 0;
	size_t len = strlen(name);

	while (environ[i])
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * get_path - Locates the executable in the PATH
 * @command: The command name
 * Return: Full path or NULL
 */
char *get_path(char *command)
{
	char *path_env, *path_copy, *dir, *full_path;
	struct stat st;

	/* If command contains a slash, treat as absolute path */
	if (strchr(command, '/') != NULL)
	{
		if (stat(command, &st) == 0)
			return (strdup(command));
		return (NULL);
	}

	path_env = get_env("PATH");
	if (!path_env || strlen(path_env) == 0)
		return (NULL);

	path_copy = strdup(path_env);
	dir = strtok(path_copy, ":");

	while (dir)
	{
		/* Allocate space for dir + / + command + null terminator */
		full_path = malloc(strlen(dir) + strlen(command) + 2);
		if (!full_path)
		{
			free(path_copy);
			return (NULL);
		}
		sprintf(full_path, "%s/%s", dir, command);

		if (stat(full_path, &st) == 0)
		{
			free(path_copy);
			return (full_path);
		}
		free(full_path);
		dir = strtok(NULL, ":");
	}

	free(path_copy);
	return (NULL);
}
