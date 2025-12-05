/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 23:22:51 by juan-her          #+#    #+#             */
/*   Updated: 2025/12/05 20:45:58 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	ft_get_info(char **ag, int *files)
{
	char	*line;
	char	*limit;
	int		fd_tmp;

	fd_tmp = open(".here_doc", O_WRONLY | O_CREAT | O_APPEND, 0644);
	limit = ft_strjoin(ag[2], "\n");
	while (1)
	{
		write(1, "here_doc>", 9);
		line = get_next_line(0);
		if (line)
			write(fd_tmp, line, ft_strlen(line));
		if (!line || ft_strnstr(line, limit, ft_strlen(line)) != NULL)
			break ;
		free(line);
	}
	free(line);
	close(fd_tmp);
	files[0] = open(".here_doc", O_RDONLY);
	if (files[0] == -1)
		ft_error();
}

static void	ft_parsing_files(char **ag, int *files, int ac)
{
	if (ac < 5)	
	{
		ft_putstr_fd("Error: Invalid number of arguments", 2);
		ft_error();
	}
	if (ft_strncmp(ag[1], "here_doc", 8) == 0)
		ft_get_info(ag, files);
	else
	{
		files[0] = open(ag[1], O_RDONLY);
		if (files[0] == -1)
			ft_error();
	}
	files[1] = open(ag[ac - 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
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

static void	ft_middle_pipes(int ac, char **env, char **ag, int *fd)
{
	int		fd2[2];
	int		i;
	pid_t	pid_middle;

	i = 2;
	while (++i < (ac - 2))
	{
		if (pipe(fd2) == -1)
			ft_error();
		pid_middle = fork();
		if (pid_middle == -1)
			ft_error();
		if (pid_middle == 0)
			ft_middle_child_process(ag[i], env, fd, fd2);
		close(fd[0]);
		close(fd2[1]);
		fd[0] = fd2[0];
	}
}

int	main(int ac, char **ag, char **env)
{
	int		fd[2];
	int		files[2];
	pid_t	pid_first;
	pid_t	pid_last;

	ft_parsing_files(ag, files, ac);
	if (pipe(fd) == -1)
		ft_error();
	pid_first = fork();
	if (pid_first == -1)
		ft_error();
	if (pid_first == 0)
		ft_first_child_process(ag, env, fd, files);
	if (ac > 5)
		ft_middle_pipes(ac, env, ag, fd);
	pid_last = fork();
	if (pid_last == -1)
		ft_error();
	if (pid_last == 0)
		ft_last_child_process(ag[ac - 2], env, fd, files);
	ft_cleans_fd(fd, files);
	while (wait(NULL) != -1)
		;
	return (0);
}
