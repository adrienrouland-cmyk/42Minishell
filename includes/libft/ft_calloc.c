/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 14:07:13 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/17 09:15:38 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*dst;
	size_t	total_size;

	total_size = nmemb * size;
	if (nmemb > 0 && total_size / nmemb != size)
		return (NULL);
	dst = malloc(size * nmemb);
	if (!dst)
		return (NULL);
	dst = ft_memset(dst, 0, size * nmemb);
	return (dst);
}

/*#include<stdio.h>
int main ()
{
	int i = 0;
	int *dst = ft_calloc(4,4);
	while (i < 4)
	{
		printf ("%d", dst[i]);
		i++;
	}
	return (0);
}*/