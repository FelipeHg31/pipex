/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 23:25:24 by juan-her          #+#    #+#             */
/*   Updated: 2025/12/05 15:15:23 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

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

void	ft_middle_child_process(char *cmd, char **env, int *fd_in, int *fd_out)
{
	dup2(fd_in[0], STDIN_FILENO);
	dup2(fd_out[1], STDOUT_FILENO);
	close(fd_in[0]);
	close(fd_in[1]);
	close(fd_out[0]);
	close(fd_out[1]);
	ft_execute(cmd, env);
	exit(1);
}

void	ft_last_child_process(char *cmd, char **env, int *fd, int *files)
{
	dup2(fd[0], STDIN_FILENO);
	dup2(files[1], STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	close(files[0]);
	close(files[1]);
	ft_execute(cmd, env);
	exit(1);
}
