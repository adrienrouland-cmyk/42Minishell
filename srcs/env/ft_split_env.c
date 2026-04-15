/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_env.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 17:11:12 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 16:13:34 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*ft_strncpy_env(const char *src, int size)
{
	int		i;
	char	*dst;

	dst = malloc(sizeof(char) * size + 1);
	if (!dst)
		return (NULL);
	i = 0;
	while (i < size)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

static char	*ft_substr_env(char const *s, unsigned int start)
{
	char	*dest;
	size_t	i;
	size_t	size_max;

	i = 0;
	if (start > ft_strlen(s))
	{
		dest = malloc(1);
		*dest = '\0';
		return (dest);
	}
	size_max = ft_strlen((s + start));
	dest = malloc(sizeof(char) * size_max + 1);
	if (!dest)
		return (NULL);
	while (s && s[start + i])
	{
		dest[i] = s[start + i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	**ft_split_env(char const *s)
{
	char	*c;
	char	**dst;
	int		i;

	dst = malloc(sizeof(char *) * 3);
	if (!dst)
		return (NULL);
	c = ft_strchr(s, '=');
	if (!c)
		return (free(dst), NULL);
	i = c - s;
	dst[0] = ft_strncpy_env(s, i);
	dst[1] = ft_substr_env(s, i + 1);
	dst[2] = NULL;
	return (dst);
}
