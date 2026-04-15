/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 16:12:11 by arouland          #+#    #+#             */
/*   Updated: 2026/02/28 15:54:56 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	check_tokens(t_token **tokens, int i)
{
	while (tokens[i])
	{
		if (tokens[i]->type & OPERATOR)
		{
			if (check_operator(tokens, i) == 1)
				return (1);
		}
		else if (tokens[i]->type == OUT_PARENTHESES)
		{
			if (check_out_paren(tokens, i) == 1)
				return (1);
		}
		else if (tokens[i]->type == IN_PARENTHESES)
		{
			if (check_in_paren(tokens, i) == 1)
				return (1);
		}
		else if (tokens[i]->type & REDIR)
		{
			if (check_redir(tokens, i) == 1)
				return (1);
		}
		i++;
	}
	return (0);
}

int	check_syntax(t_token **tokens)
{
	int	i;

	if (!tokens || !tokens[0])
		return (0);
	if (tokens[0]->type & OPERATOR || tokens[0]->type == OUT_PARENTHESES
		|| !ft_strcmp(tokens[0]->content, "&") || !ft_strcmp(tokens[0]->content,
			";"))
		return (print_syntax_error(tokens[0]->content));
	i = 0;
	if (check_tokens(tokens, i) == 1)
		return (1);
	return (0);
}
