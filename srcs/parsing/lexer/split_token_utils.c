/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_token_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:24:12 by arouland          #+#    #+#             */
/*   Updated: 2026/02/26 13:47:21 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	is__quote(char c)
{
	return (c == '\'' || c == '\"');
}

int	is_spe(const char *str, int i)
{
	if (str[i] == '&' && str[i + 1] == '&')
		return (2);
	if (str[i] == '|' && str[i + 1] == '|')
		return (2);
	if (str[i] == '<' && str[i + 1] == '<')
		return (2);
	if (str[i] == '>' && str[i + 1] == '>')
		return (2);
	if (str[i] == '|' || str[i] == '<' || str[i] == '>' || str[i] == '('
		|| str[i] == ')')
		return (1);
	return (0);
}

void	ft_add_inword(int i[3], int d)
{
	i[1]++;
	i[2] = d;
}
