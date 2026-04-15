/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:56:39 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/15 12:52:49 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_cmpset(char c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static int	ft_strlen_trim(char const *s1, char const *set)
{
	int	i;
	int	j;

	i = 0;
	j = ft_strlen(s1) - 1;
	while (s1[i] && ft_cmpset(s1[i], set))
		i++;
	while (j >= i && ft_cmpset(s1[j], set))
		j--;
	return (j - i + 1);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		i;
	int		j;
	int		len;
	char	*dst;

	i = 0;
	j = 0;
	len = ft_strlen_trim(s1, set);
	dst = malloc(sizeof(char) * (len + 1));
	if (!dst)
		return (NULL);
	while (ft_cmpset(s1[i], set))
		i++;
	while (j < len)
	{
		dst[j] = s1[i + j];
		j++;
	}
	dst[j] = '\0';
	return (dst);
}

/*#include <stdio.h>

int main ()
{
	char *s1 ="ABABABBABABABAjeABQN dorsBQBQBQBBQBQNQNQ";
	char *set = "ABQN";

	printf("%s", ft_strtrim(s1, set));
	return (0);
}*/