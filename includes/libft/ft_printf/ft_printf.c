/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:10:45 by ymoumene          #+#    #+#             */
/*   Updated: 2025/12/14 15:55:27 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_params(int i, const char *str, va_list params)
{
	if (str[i] == 'c')
		return (ft_putchar_pf(params));
	if (str[i] == 's')
		return (ft_putstr_pf(va_arg(params, char *)));
	if (str[i] == 'p')
		return (ft_putptr_pf(params));
	if (str[i] == 'd' || str[i] == 'i')
		return (ft_putnbr_pf(params));
	if (str[i] == 'u')
		return (ft_unputnbr_pf(params));
	if (str[i] == 'x')
		return (ft_hexlower_pf(params));
	if (str[i] == 'X')
		return (ft_hexupper_pf(params));
	if (str[i] == '%')
	{
		write(1, "%", 1);
		return (1);
	}
	return (0);
}

int	ft_printf(const char *str, ...)
{
	int		i;
	int		len;
	va_list	params;

	i = 0;
	len = 0;
	if (!str)
		return (-1);
	va_start(params, str);
	while (str[i])
	{
		if (str[i] == '%' && str[i + 1])
		{
			i++;
			len += ft_params(i, str, params);
		}
		else
		{
			write(1, &str[i], 1);
			len++;
		}
		i++;
	}
	va_end(params);
	return (len);
}

/*int main ()
{
	int c;

	c = ft_printf("hello %d %s %p");
	ft_printf("%d",c);
	return (0);
}*/
