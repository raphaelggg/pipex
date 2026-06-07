/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragolden <ragolden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 14:17:37 by ragolden          #+#    #+#             */
/*   Updated: 2026/04/29 17:13:19 by ragolden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft.h"
# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

void	first_child(char **av, int *pipe_fd, char **envp);
void	second_child(char **av, int *pipe_fd, char **envp);
void	exec(char *cmd, char **envp);

char	**find_paths(char **envp);
char	*get_cmd_path(char *cmd, char **paths);

void	perror_exit(char *context);
void	free_tab(char **tab);

#endif