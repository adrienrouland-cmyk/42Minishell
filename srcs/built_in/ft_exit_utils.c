/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 13:56:45 by arouland          #+#    #+#             */
/*   Updated: 2026/02/28 09:20:43 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include <limits.h>

int	tab_size(char **args)
{
	int	i;

	i = 0;
	if (!args)
		return (0);
	while (args[i])
		i++;
	return (i);
}

int	ft_is_overflow(long nb, int next_nb, int negative)
{
	if (negative == 1)
	{
		if (nb > LONG_MAX / 10 || (nb == LONG_MAX / 10 && next_nb > LONG_MAX
				% 10))
			return (1);
	}
	else
	{
		if (nb > -(LONG_MIN / 10) || (nb == -(LONG_MIN / 10) && next_nb > \
				-(LONG_MIN % 10)))
			return (1);
	}
	return (0);
}

int	ft_is_space(char c)
{
	if (c == 9 || c == 10 || c == 11 || c == 12 || c == 13 || c == 32)
		return (1);
	return (0);
}
