/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:19:49 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 12:21:07 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*ft_choose_match(int quote[2], int parenthesis[2])
{
	if (quote[0] == -1)
		return ("'");
	if (quote[1] == -1)
		return ("\"");
	if (parenthesis[0] > parenthesis[1])
		return (")");
	return ("newline");
}

char	*ft_search_matching(char *line)
{
	int	i;
	int	quote[2];
	int	parenthesis[2];

	i = 0;
	quote[0] = 1;
	quote[1] = 1;
	parenthesis[0] = 0;
	parenthesis[1] = 0;
	while (line && line[i])
	{
		if (line[i] == 39 && quote[1] == 1)
			quote[0] *= -1;
		if (line[i] == 34 && quote[0] == 1)
			quote[1] *= -1;
		if (line[i] == 40 && quote[0] == 1 && quote[1] == 1)
			parenthesis[0]++;
		if (line[i] == 41 && quote[0] == 1 && quote[1] == 1)
			parenthesis[1]++;
		i++;
	}
	return (ft_choose_match(quote, parenthesis));
}
