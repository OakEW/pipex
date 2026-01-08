/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_ult.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 13:43:40 by ywang2            #+#    #+#             */
/*   Updated: 2026/01/08 15:51:17 by ywang2           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*check_exec(char *path, char **to_free, char **to_free2)
{
	if (access(path, F_OK) == 0)
	{
		if (access(path, X_OK) == 0)
			return (path);
		perror("Permission denied");
		clean(to_free);
		if (to_free2)
			clean(to_free2);
		free(path);
		exit(126);
	}
	return (NULL);
}

int	is_emt(char *str)
{
	if (*str == 0)
		return (1);
	while (*str != 0)
	{
		if (*str <= ' ')
			str++;
		else
			break ;
	}
	if (*str == 0)
		return (1);
	else
		return (0);
}
