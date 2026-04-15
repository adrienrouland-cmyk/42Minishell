/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 11:03:11 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/26 11:29:39 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

/*librairies*/
# include <stdarg.h>
# include <unistd.h>

int	ft_putchar_pf(va_list params);
int	ft_putstr_pf(char *s);
int	ft_printf(const char *str, ...);
int	ft_putnbr_pf(va_list params);
int	ft_hexupper_pf(va_list params);
int	ft_hexlower_pf(va_list params);
int	ft_unputnbr_pf(va_list params);
int	ft_putptr_pf(va_list params);

#endif
