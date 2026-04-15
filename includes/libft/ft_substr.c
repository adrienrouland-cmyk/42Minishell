/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:57:37 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/26 09:50:09 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dest;
	size_t	i;
	size_t	size_max;

	i = 0;
	if (start > ft_strlen(s))
	{
		dest = malloc (1);
		*dest = '\0';
		return (dest);
	}
	size_max = ft_strlen((s + start));
	if (size_max >= len)
		dest = ft_gc_malloc(len + 1, sizeof(char));
	else
		dest = ft_gc_malloc(size_max + 1, sizeof(char));
	if (!dest)
		return (NULL);
	while (i < len && s[start + i])
	{
		dest[i] = s[start + i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

/*#include <stdio.h>

int	main(void)
{
	char	*s;
	char	*sub;

	s = "42 School";
	sub = ft_substr(s, 3, 6);
	printf("%s\n", sub);
	free(sub);
	return (0);
}*/
