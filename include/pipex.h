/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:18:24 by ywang2            #+#    #+#             */
/*   Updated: 2026/01/08 15:39:54 by ywang2           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdlib.h>

int		count_words(char const *s, char c);
char	*copy_word(char const *s, char c);
void	clean(char **str);
char	**malloc_split(char *s, char c);
char	**ft_split(char *s, char c);

char	*ft_strdup(char *s);
size_t	ft_strlen(char *str);
char	*ft_strjoin(char*s1, char*s2);
char	**make_path(char **envp);
char	*get_bin(int x, char **argv, char **envp);

int		is_emt(char *str);
char	*check_exec(char *path, char **to_free, char **to_free2);

int		child_a_process(int *fd, int *fd_pipe, char **argv, char **envp);
int		child_b_process(int *fd, int *fd_pipe, char **argv, char **envp);
int		pipex(int *fd, int *fd_pipe, char **argv, char **envp);

#endif