/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 00:54:03 by juan-her          #+#    #+#             */
/*   Updated: 2025/11/27 00:59:04 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_first_child_process(char **ag, char **env, int *fd)
{
	int	file;

	file = open(ag[1], O_RDONLY);
	if (file == -1)
		ft_error();
	dup2(fd[1], STDOUT_FILENO);
	dup2(file, STDIN_FILENO);
	close(fd[0]);
	close(fd[1]);
	close(file);
	ft_execute(ag[2], env);
}

void	ft_second_child_process(char **ag, char **env, int *fd)
{
	int	file;

	file = open(ag[4], O_WRONLY);
	if (file == -1)
		ft_error();
	dup2(fd[0], STDIN_FILENO);
	dup2(file, STDOUT_FILENO);
	close(fd[1]);
	close(fd[0]);
	close(file);
	ft_execute(ag[3], env);
}
