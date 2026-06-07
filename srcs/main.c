/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragolden <ragolden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:39:48 by ragolden          #+#    #+#             */
/*   Updated: 2026/04/29 17:49:26 by ragolden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static pid_t	error_fork(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		perror_exit("fork");
	return (pid);
}

int	main(int ac, char **av, char **envp)
{
	int		p_fd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (ac != 5)
		return (ft_putstr_fd("usage: ./pipex f1 c1 c2 f2\n", 2), 1);
	if (pipe(p_fd) == -1)
		perror_exit("pipe");
	pid1 = error_fork();
	if (pid1 == 0)
		first_child(av, p_fd, envp);
	pid2 = error_fork();
	if (pid2 == 0)
		second_child(av, p_fd, envp);
	close(p_fd[0]);
	close(p_fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (0);
}
