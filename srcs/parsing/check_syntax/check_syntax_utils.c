/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 12:46:20 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 14:37:57 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	print_syntax_error(char *token)
{
	char	*dest;	

	dest = ft_strjoin("minishell: syntax error near unexpected token `", token);
	dest = ft_strjoin(dest, "'\n");
	ft_putstr_fd(dest, 2);
	return (1);
}

int	check_operator(t_token **tokens, int i)
{
	int	j;

	j = i + 1;
	if (!tokens[j])
		return (print_syntax_error("newline"));
	else if (tokens[j]->type & OPERATOR || tokens[j]->type == OUT_PARENTHESES)
		return (print_syntax_error(tokens[j]->content));
	return (0);
}

int	check_out_paren(t_token **tokens, int i)
{
	int	j;

	j = i + 1;
	if (tokens[j] && (tokens[j]->type == WORD
			|| tokens[j]->type == IN_PARENTHESES))
		return (print_syntax_error(tokens[j]->content));
	return (0);
}

int	check_in_paren(t_token **tokens, int i)
{
	if (!tokens[i + 1])
		return (print_syntax_error("newline"));
	if (tokens[i + 1]->type == OUT_PARENTHESES)
		return (print_syntax_error(")"));
	if (tokens[i + 1]->type & OPERATOR)
		return (print_syntax_error(tokens[i + 1]->content));
	return (0);
}

int	check_redir(t_token **tokens, int i)
{
	if (!tokens[i + 1])
		return (print_syntax_error("newline"));
	else if (tokens[i + 1]->type != WORD)
		return (print_syntax_error(tokens[i + 1]->content));
	return (0);
}
