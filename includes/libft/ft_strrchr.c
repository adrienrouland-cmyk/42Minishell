/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 14:19:49 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/15 15:39:26 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;
	int	j;

	i = 0;
	j = -1;
	while (s[i] != '\0')
	{
		if (s[i] == (unsigned char)c)
		{
			j = i;
		}
		i++;
	}
	if (c == '\0')
		return ((char *)&s[i]);
	else if (j >= 0)
		return ((char *)&s[j]);
	return (NULL);
}
