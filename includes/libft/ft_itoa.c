/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:45:51 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/26 13:22:50 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_strlen_itoa(long nb)
{
	int	count;

	count = 0;
	if (nb < 0)
	{
		count++;
		nb *= -1;
	}
	while (nb > 9)
	{
		nb /= 10;
		count++;
	}
	count++;
	return (count);
}

char	*ft_itoa(int n)
{
	int		i;
	int		sign;
	char	*dst;
	long	nb;

	nb = n;
	i = ft_strlen_itoa(nb);
	sign = 0;
	dst = ft_gc_malloc(i + 1, sizeof(char));
	if (nb < 0)
	{
		sign = 1;
		nb *= -1;
	}
	dst[i] = '\0';
	i--;
	while (i >= sign)
	{
		dst[i] = (nb % 10) + '0';
		nb /= 10;
		i--;
	}
	if (sign == 1)
		dst[0] = '-';
	return (dst);
}

/*#include<stdio.h>

int	main(void)
{
	char *dst = ft_itoa(-789);
	printf ("%s", dst );
	return (0);
}*/