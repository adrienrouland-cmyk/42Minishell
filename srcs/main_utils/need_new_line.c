/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   need_new_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 11:20:32 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 12:16:38 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_quote_not_closed(char *line)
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
	if (quote[0] == -1 || quote[1] == -1 || parenthesis[0] > parenthesis[1])
		return (1);
	return (0);
}

static int	ft_operator_not_closed(char *line, int len)
{
	if (line && len >= 2 && ft_strcmp(line + (len - 2), "&&") == 0)
		return (1);
	if (line && len >= 1 && ft_strcmp(line + (len - 1), "|") == 0)
		return (1);
	return (0);
}

int	ft_need_new_line(char *line)
{
	int	quote;
	int	operator;
	int	len;

	len = ft_strlen(line);
	quote = ft_quote_not_closed(line);
	operator = ft_operator_not_closed(line, len);
	if (len > 0 && line[len - 1] == '\\')
		return (1);
	if (quote || operator)
		return (1);
	return (0);
}
