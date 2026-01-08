/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_bin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:18:04 by ywang2            #+#    #+#             */
/*   Updated: 2026/01/08 15:38:50 by ywang2           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_strdup(char *s)
{
	char	*dup;
	int		i;

	i = 0;
	dup = (char *) malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (dup == 0)
		return (0);
	while (s[i] != 0)
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

size_t	ft_strlen(char *str)
{
	int	x;

	x = 0;
	if (!str)
		return (0);
	while (str[x] != '\0')
		x++;
	return (x);
}

char	*ft_strjoin(char*s1, char*s2)
{
	char	*join;
	int		i;

	i = 0;
	join = (char *) malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (join == 0)
		return (NULL);
	while (*s1 != 0)
	{
		join[i] = *s1;
		i++;
		s1++;
	}
	while (*s2 != 0)
	{
		join[i] = *s2;
		i++;
		s2++;
	}
	join[i] = 0;
	return (join);
}

char	**make_path(char **envp)
{
	char	**path;
	int		i;

	i = -1;
	if (!envp)
		return (NULL);
	path = NULL;
	while (envp[++i] != 0)
	{
		if (envp[i][0] == 'P' && envp[i][1] == 'A' &&
			envp[i][2] == 'T' && envp[i][3] == 'H')
		{
			path = ft_split(&envp[i][5], ':');
			if (!path)
				return (NULL);
		}
	}
	return (path);
}

char	*get_bin(int x, char **argv, char **envp)
{
	char	**path;
	char	**cmd;
	char	*bin;
	int		i;

	i = -1;
	cmd = ft_split(argv[x], ' ');
	if (!cmd || is_emt(argv[x]))
		return (clean(cmd), NULL);
	bin = ft_strdup(cmd[0]);
	if (check_exec(bin, cmd, NULL))
		return (clean(cmd), bin);
	free(bin);
	path = make_path(envp);
	if (!path)
		return (perror("command not found"), clean(cmd), exit(127), NULL);
	while (path[++i])
	{
		bin = ft_strjoin(path[i], cmd[0]);
		if (check_exec(bin, cmd, path))
			return (clean(path), clean(cmd), bin);
		free(bin);
	}
	return (clean(path), clean(cmd), NULL);
}
