/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ragolden <ragolden@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 17:12:36 by ragolden          #+#    #+#             */
/*   Updated: 2026/04/29 17:24:55 by ragolden         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	count_words(char const *s, char sep)
{
	int	count;

	count = 0;
	while (*s)
	{
		while (*s == sep)
			s++;
		if (*s)
			count++;
		while (*s && *s != sep)
			s++;
	}
	return (count);
}

int	retrieval(char **tab, char const *s, char sep)
{
	char const	*tmp;
	int			i;

	i = 0;
	while (*s)
	{
		while (*s == sep)
			s++;
		tmp = s;
		while (*tmp && *tmp != sep)
			tmp++;
		if (tmp > s)
		{
			tab[i] = ft_substr(s, 0, tmp - s);
			if (!tab[i])
				return (0);
			i++;
			s = tmp;
		}
	}
	tab[i] = NULL;
	return (1);
}

void	free_arg(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

char	**ft_split(char const *s, char c)
{
	char	**new;
	int		size;

	if (!s)
		return (NULL);
	size = count_words(s, c);
	new = malloc(sizeof(char *) * (size + 1));
	if (!new)
		return (NULL);
	if (!retrieval(new, s, c))
	{
		free_arg(new);
		return (NULL);
	}
	return (new);
}

/*#include <stdio.h>

int	main(void)
{
	char **res;
	int i;

	res = ft_split("  Hello  world 42  ", ' ');
	if (!res)
		return (1);
	i = 0;
	while (res[i])
	{
		printf("word[%d] = '%s'\n", i, res[i]);
		i++;
	}
	i = 0;
	while (res[i])
		free(res[i++]);
	free(res);
	return (0);
}*/