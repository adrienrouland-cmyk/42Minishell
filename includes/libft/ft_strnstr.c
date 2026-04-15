/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 11:08:09 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/15 15:43:18 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	k;

	i = 0;
	k = ft_strlen(little);
	if (!*little)
		return ((char *)big);
	while (i + k <= len && big[i])
	{
		if (!ft_strncmp(&big[i], little, k))
			return (&((char *)big)[i]);
		i++;
	}
	return (NULL);
}

/*#include<stdio.h>
int main ()
{
	char *big = "this is the way";
	char *little = "the";

	printf("%s", ft_strnstr(big , little, 15));
	return (0);
}*/