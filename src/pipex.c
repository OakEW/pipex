/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:18:17 by ywang2            #+#    #+#             */
/*   Updated: 2026/01/08 16:02:14 by ywang2           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	child_a_process(int *fd, int *fd_pipe, char **argv, char **envp)
{
	char	*bin;
	char	**cmd1;

	dup2(fd[0], 0);
	dup2(fd_pipe[1], 1);
	close(fd[0]);
	close(fd[1]);
	close(fd_pipe[0]);
	close(fd_pipe[1]);
	if (access(argv[1], R_OK) == -1)
		return (perror("Permission denied"), exit (1), 1);
	bin = get_bin(2, argv, envp);
	if (!bin)
	{
		perror("command not found");
		exit (127);
	}
	cmd1 = ft_split(argv[2], ' ');
	execve(bin, cmd1, envp);
	perror("execve failed");
	free (bin);
	clean (cmd1);
	exit (127);
}

int	child_b_process(int *fd, int *fd_pipe, char **argv, char **envp)
{
	char	*bin;
	char	**cmd2;

	dup2(fd_pipe[0], 0);
	dup2(fd[1], 1);
	close(fd[0]);
	close(fd[1]);
	close(fd_pipe[0]);
	close(fd_pipe[1]);
	if (access(argv[4], W_OK) == -1)
		return (perror("Permission denied"), exit (1), 1);
	bin = get_bin(3, argv, envp);
	if (!bin)
	{
		perror("command not found");
		exit (127);
	}
	cmd2 = ft_split(argv[3], ' ');
	execve(bin, cmd2, envp);
	perror("execve failed");
	free (bin);
	clean (cmd2);
	exit (127);
}

int	pipex(int *fd, int *fd_pipe, char **argv, char **envp)
{
	pid_t	pid[2];
	int		status;
	int		id;
	int		ret;

	id = 1;
	pid[0] = fork();
	if (pid[0] == 0)
		child_a_process(fd, fd_pipe, argv, envp);
	if (pid[0] < 0)
		return (perror("fork fail"), 0);
	pid[1] = fork();
	if (pid[1] == 0)
		child_b_process(fd, fd_pipe, argv, envp);
	if (pid[1] < 0)
		return (perror("fork fail"), 0);
	close(fd_pipe[0]);
	close(fd_pipe[1]);
	while (id > 0)
	{
		id = wait(&status);
		if (id == pid[1])
			ret = status;
	}
	return (WEXITSTATUS(ret));
}

int	main(int argc, char **argv, char **envp)
{
	int	fd[2];
	int	fd_pipe[2];
	int	i;

	if (argc != 5)
		exit (1);
	if (pipe(fd_pipe) < 0)
		return (perror("pipe fail"), 0);
	fd[0] = open(argv[1], O_RDONLY);
	if (fd[0] < 0)
		perror(argv[1]);
	fd[1] = open(argv[4], O_CREAT | O_TRUNC | O_RDWR, 0644);
	if (fd[1] < 0)
		perror(argv[4]);
	i = pipex(fd, fd_pipe, argv, envp);
	close(fd[0]);
	close(fd[1]);
	return (i);
}
