/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 00:53:59 by juan-her          #+#    #+#             */
/*   Updated: 2025/11/28 15:57:49 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	ft_parsing_files(char **ag, int *files)
{
	files[0] = open(ag[1], O_RDONLY);
	if (files[0] == -1)
		ft_error();
	files[1] = open(ag[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (files[1] == -1)
		ft_error();
}

static void	ft_cleans_fd(int *fd, int *files)
{
	close(fd[0]);
	close(fd[1]);
	close(files[0]);
	close(files[1]);
}

int	main(int ac, char **ag, char **env)
{
	int		fd[2];
	int		files[2];
	pid_t	pid1;
	pid_t	pid2;

	if (ac != 5)
		return (ft_putstr_fd("Error: Invalid number of arguments", 2), 1);
	ft_parsing_files(ag, files);
	if (pipe(fd) == -1)
		ft_error();
	pid1 = fork();
	if (pid1 == -1)
		ft_error();
	if (pid1 == 0)
		ft_first_child_process(ag, env, fd, files);
	pid2 = fork();
	if (pid2 == -1)
		ft_error();
	if (pid2 == 0)
		ft_second_child_process(ag, env, fd, files);
	ft_cleans_fd(fd, files);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
	return (0);
}
