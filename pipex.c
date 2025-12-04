/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 00:54:03 by juan-her          #+#    #+#             */
/*   Updated: 2025/11/28 15:57:27 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_first_child_process(char **ag, char **env, int *fd, int *files)
{
	dup2(fd[1], STDOUT_FILENO);
	dup2(files[0], STDIN_FILENO);
	close(fd[0]);
	close(fd[1]);
	close(files[0]);
	close(files[1]);
	ft_execute(ag[2], env);
	exit(1);
}

void	ft_second_child_process(char **ag, char **env, int *fd, int *files)
{
	dup2(fd[0], STDIN_FILENO);
	dup2(files[1], STDOUT_FILENO);
	close(fd[1]);
	close(fd[0]);
	close(files[0]);
	close(files[1]);
	ft_execute(ag[3], env);
	exit(1);
}
