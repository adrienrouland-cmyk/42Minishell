/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:21:25 by arouland          #+#    #+#             */
/*   Updated: 2026/02/26 13:47:00 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

t_token_type	assign_type(char *str)
{
	if (strcmp(str, "|") == 0)
		return (PIPE);
	else if (strcmp(str, "&&") == 0)
		return (ANDIF);
	else if (strcmp(str, "||") == 0)
		return (ORIF);
	else if (strcmp(str, "<") == 0)
		return (REDIR_IN);
	else if (strcmp(str, ">") == 0)
		return (REDIR_OUT);
	else if (strcmp(str, ">>") == 0)
		return (REDIR_APPEND);
	else if (strcmp(str, "<<") == 0)
		return (REDIR_HEREDOC);
	else if (strcmp(str, "(") == 0)
		return (IN_PARENTHESES);
	else if (strcmp(str, ")") == 0)
		return (OUT_PARENTHESES);
	else
		return (WORD);
}

t_token	*ft_tokenize(char *str)
{
	t_token	*token;

	token = ft_gc_malloc(1, sizeof(t_token));
	if (!token)
		return (NULL);
	token->content = ft_strdup(str);
	token->type = assign_type(token->content);
	return (token);
}

t_token	**tokenize_line(char *line)
{
	t_token	**tokens;
	char	**tab;
	int		i;

	tab = ft_split_token(line, ' ');
	if (!tab)
		return (NULL);
	tokens = ft_gc_malloc(ft_tab_size(tab) + 1, sizeof(t_token *));
	if (!tokens)
		return (NULL);
	i = 0;
	while (tab[i])
	{
		tokens[i] = ft_tokenize(tab[i]);
		if (!tokens[i])
			return (NULL);
		i++;
	}
	tokens[i] = NULL;
	return (tokens);
}
