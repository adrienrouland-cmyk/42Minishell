/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_nbr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 10:20:18 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/25 13:34:03 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putnbr(long nb)
{
	char	c;
	int		len;

	len = 0;
	if (nb < 0)
	{
		len += write(1, "-", 1);
		nb *= -1;
	}
	if (nb >= 10)
		len += ft_putnbr(nb / 10);
	c = (nb % 10) + '0';
	len += write(1, &c, 1);
	return (len);
}

int	ft_putnbr_pf(va_list params)
{
	long	nb;

	nb = va_arg(params, int);
	return (ft_putnbr(nb));
}

static int	ft_unputnbr(unsigned int nb)
{
	unsigned int	len;
	char			c;

	len = 0;
	if (nb == 0)
		return (write(1, "0", 1));
	if (nb >= 10)
		len += ft_unputnbr(nb / 10);
	c = (nb % 10) + '0';
	len += write(1, &c, 1);
	return (len);
}

int	ft_unputnbr_pf(va_list params)
{
	unsigned int	nb;

	nb = va_arg(params, unsigned int);
	return (ft_unputnbr(nb));
}
