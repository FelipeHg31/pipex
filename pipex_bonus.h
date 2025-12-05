/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juan-her <juan-her@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 23:23:51 by juan-her          #+#    #+#             */
/*   Updated: 2025/12/05 20:35:39 by juan-her         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_C
# define PIPEX_BONUS_C

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <errno.h>
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include "libft.h"

char	*get_next_line(int fd);
void	ft_first_child_process(char **ag, char **env, int *fd, int *files);
void	ft_middle_child_process(char *cmd, char **env, int *fd_in, int *fd_out);
void	ft_last_child_process(char *cmd, char **env, int *fd, int *files);
void	ft_execute(char *str, char **env);
void	ft_error(void);

#endif
