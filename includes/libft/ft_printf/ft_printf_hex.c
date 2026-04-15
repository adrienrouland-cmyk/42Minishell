/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_hex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 10:19:39 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/26 11:26:53 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putnbr_hex(unsigned int nb, char *base)
{
	int	len;

	len = 0;
	if (nb == 0)
		return (write(1, "0", 1));
	if (nb >= 16)
		len += ft_putnbr_hex(nb / 16, base);
	len += write(1, &base[nb % 16], 1);
	return (len);
}

static long	ft_putnbr_hex_p(unsigned long nb, char *base)
{
	int	len;

	len = 0;
	if (nb == 0)
		return (write(1, "0", 1));
	if (nb >= 16)
		len += ft_putnbr_hex_p(nb / 16, base);
	len += write(1, &base[nb % 16], 1);
	return (len);
}

int	ft_hexlower_pf(va_list params)
{
	int	n;
	int	len;

	n = va_arg(params, int);
	len = ft_putnbr_hex(n, "0123456789abcdef");
	return (len);
}

int	ft_hexupper_pf(va_list params)
{
	int	n;
	int	len;

	n = va_arg(params, int);
	len = ft_putnbr_hex(n, "0123456789ABCDEF");
	return (len);
}

int	ft_putptr_pf(va_list params)
{
	unsigned long	n;
	int				len;

	n = (unsigned long)va_arg(params, void *);
	if (!n)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	len = 0;
	len += write(1, "0x", 2);
	if (n == 0)
	{
		len += write(1, "0", 1);
		return (len);
	}
	len += ft_putnbr_hex_p(n, "0123456789abcdef");
	return (len);
}
