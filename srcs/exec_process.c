/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_process.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragolden <ragolden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:16 by ragolden          #+#    #+#             */
/*   Updated: 2026/04/29 17:29:03 by ragolden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*help_path(char *cmd, char **envp)
{
	char	**all_paths;
	char	*final_path;

	all_paths = find_paths(envp);
	if (!all_paths)
		return (NULL);
	final_path = get_cmd_path(cmd, all_paths);
	free_tab(all_paths);
	return (final_path);
}

void	exec(char *cmd, char **envp)
{
	char	**cmd_args;
	char	*path;

	cmd_args = ft_split(cmd, ' ');
	if (!cmd_args)
		exit(1);
	path = help_path(cmd_args[0], envp);
	if (!path)
	{
		free_tab(cmd_args);
		ft_putstr_fd("pipex: command not found\n", 2);
		exit(127);
	}
	if (execve(path, cmd_args, envp) == -1)
	{
		perror("pipex: execution failed");
		free(path);
		free_tab(cmd_args);
		exit(126);
	}
}

void	first_child(char **av, int *pipe_fd, char **envp)
{
	int	infile;

	infile = open(av[1], O_RDONLY);
	if (infile == -1)
		perror_exit("pipex: Infile");
	dup2(infile, STDIN_FILENO);
	dup2(pipe_fd[1], STDOUT_FILENO);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	close(infile);
	exec(av[2], envp);
}

void	second_child(char **av, int *pipe_fd, char **envp)
{
	int	outfile;

	outfile = open(av[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile == -1)
		perror_exit("pipex: Outfile");
	dup2(pipe_fd[0], STDIN_FILENO);
	dup2(outfile, STDOUT_FILENO);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	close(outfile);
	exec(av[3], envp);
}
