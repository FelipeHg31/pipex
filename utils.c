/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 00:54:05 by juan-her          #+#    #+#             */
/*   Updated: 2025/11/26 18:38:10 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_error(void)
{
	perror("Error");
	exit(EXIT_FAILURE);
}

static void	ft_free_split(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static char	*ft_find_path(char *cmd, char **env)
{
	char	**paths;
	char	*path;
	char	*url_path;
	int		i;

	i = 0;
	while (env[i] && ft_strnstr(env[i], "PATH=", 5) == 0)
		i++;
	if (!env[i])
		ft_error();
	paths = ft_split(env[i] + 5, ':');
	i = 0;
	while (paths[i])
	{
		url_path = ft_strjoin(paths[i], "/");
		path = ft_strjoin(url_path, cmd);
		free(url_path);
		if (access(path, X_OK) == 0)
		{
			ft_free_split(paths);
			return (path);
		}
		i++;
	}
	i = -1;
	ft_free_split(paths);
	return (0);
}

void	ft_execute(char *str, char **env)
{
	char	**cmd;
	char	*path;
	int		i;

	i = -1;
	cmd = ft_split(str, ' ');
	if (!cmd || !cmd[0])
	{
		ft_free_split(cmd);
		ft_error();
	}
	path = ft_find_path(cmd[0], env);
	if (!path)
	{
		ft_free_split(cmd);
		ft_error();
	}
	if (execve(path, cmd, env) == -1)
	{
		free(path);
		ft_free_split(cmd);
		ft_error();
	}
}
