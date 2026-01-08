/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_split.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ywang2 <ywang2@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:18:10 by ywang2            #+#    #+#             */
/*   Updated: 2026/01/08 15:40:25 by ywang2           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	count_words(char const *s, char c)
{
	int	word;

	word = 0;
	while (*s != 0)
	{
		if (*s != c && (*(s + 1) == c || *(s + 1) == '\0'))
			word++;
		s++;
	}
	return (word);
}

char	*copy_word(char const *s, char c)
{
	char	*mot;
	int		len;

	len = 0;
	while (s[len] != c && s[len] != 0)
		len++;
	if (c == ':')
		len++;
	mot = (char *) malloc(sizeof(char) * (len + 1));
	if (mot == NULL)
		return (NULL);
	len = 0;
	while (s[len] != c && s[len] != 0)
	{
		mot[len] = s[len];
		len++;
	}
	if (c == ':')
	{
		mot[len] = '/';
		mot[len + 1] = 0;
	}
	else
		mot[len] = 0;
	return (mot);
}

void	clean(char **str)
{
	int	i;

	i = 0;
	while (str[i] != NULL)
	{
		free (str[i]);
		i++;
	}
	free (str);
}

char	**malloc_split(char *s, char c)
{
	char	**strs;

	strs = (char **) malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (strs == 0)
		return (NULL);
	return (strs);
}

char	**ft_split(char *s, char c)
{
	char	**strs;
	int		i;

	i = 0;
	strs = malloc_split(s, c);
	while (strs && *s != 0)
	{
		if (*s != c && *s != 0)
		{
			strs[i] = copy_word(s, c);
			if (strs[i] == NULL)
			{
				clean(strs);
				return (0);
			}
			i++;
			while (*s != c && *s != 0)
				s++;
		}
		else
			s++;
	}
	if (strs)
		strs[i] = 0;
	return (strs);
}
