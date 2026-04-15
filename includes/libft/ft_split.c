/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 17:11:12 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/26 13:12:10 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_check(char s, char c)
{
	if (s == c)
		return (1);
	return (0);
}

static char	*ft_fill(const char *s, char c, int i)
{
	int		j;
	int		k;
	char	*dst;

	j = 0;
	k = 0;
	if (!s)
		return (NULL);
	while (s[i + j] && !ft_check(s[j + i], c))
		j++;
	dst = ft_gc_malloc((j + 1), sizeof(char));
	if (!dst)
		return (NULL);
	while (k < j)
	{
		dst[k] = s[i + k];
		k++;
	}
	dst[k] = '\0';
	return (dst);
}

static int	ft_count_words(char const *s, char c)
{
	int	i;
	int	count;

	i = 0;
	if (!s)
		return (0);
	count = 0;
	while (s[i])
	{
		if (!ft_check(s[i], c))
		{
			count++;
			while (s[i] && !ft_check(s[i], c))
				i++;
		}
		else
			i++;
	}
	return (count);
}

static void	ft_free_all(char **dst, int j)
{
	while (j >= 0)
	{
		free(dst[j]);
		j--;
	}
	free(dst);
}

char	**ft_split(char const *s, char c)
{
	int		i;
	int		j;
	char	**dst;

	i = 0;
	j = 0;
	dst = ft_gc_malloc(ft_count_words(s, c) + 1, sizeof(char *));
	if (!dst)
		return (NULL);
	while (s[i])
	{
		if (!ft_check(s[i], c))
		{
			dst[j] = ft_fill(s, c, i);
			if (!dst[j])
				return (ft_free_all(dst, j - 1), NULL);
			j++;
			while (s[i] && !ft_check(s[i], c))
				i++;
		}
		else
			i++;
	}
	dst[j] = NULL;
	return (dst);
}

/*#include<stdio.h>

int	main(void)
{
	char **dest;
	int	i;

	i = 0;
	dest = ft_split("  tripouille  42  ", ' ');
	while(dest[i])
	{
		printf("%s",dest[i]);
		printf("\n");
		i++;
	}
	return(0);
}*/