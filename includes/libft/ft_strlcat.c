/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:01:34 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/15 14:39:37 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = 0;
	j = 0;
	k = 0;
	while (i < size && dst[i])
		i++;
	while (src[j])
		j++;
	if (size == i)
		return (size + j);
	while (src[k] && (i + k < size - 1))
	{
		dst[i + k] = src[k];
		k++;
	}
	if (i + k < size)
	{
		dst[k + i] = '\0';
	}
	return (i + j);
}
