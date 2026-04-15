/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 14:07:47 by arouland          #+#    #+#             */
/*   Updated: 2026/02/27 19:41:07 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_newline(char *str)
{
	int	j;

	if (!str)
		return (0);
	if (str[0] == '-' && (str[1] == 'n'))
	{
		j = 1;
		while (str[j])
		{
			if (str[j] != 'n')
				return (0);
			j++;
		}
		return (1);
	}
	return (0);
}

int	ft_echo(char **args)
{
	int	nline;
	int	wr_nline;
	int	i;

	i = 1;
	nline = 0;
	wr_nline = 0;
	while (args[i])
	{
		if (is_newline(args[i]) == 1 && wr_nline == 0)
			nline = 1;
		if (is_newline(args[i]) == 1 && wr_nline == 1)
			write(1, args[i], ft_strlen(args[i]));
		else if (is_newline(args[i]) == 0)
		{
			write(1, args[i], ft_strlen(args[i]));
			wr_nline = 1;
		}
		if (args[i + 1] != NULL && wr_nline == 1)
			write(1, " ", 1);
		i++;
	}
	if (nline == 0)
		write(1, "\n", 1);
	return (EXIT_SUCCESS);
}
