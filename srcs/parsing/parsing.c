/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:20:53 by arouland          #+#    #+#             */
/*   Updated: 2026/02/28 11:40:41 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_create_subshell(t_cmd *cmd, t_token **tokens, int *i)
{
	t_cmd_node	*node;
	char		*subshell_cmd;

	if (!tokens || !tokens[*i] || tokens[*i]->type != IN_PARENTHESES)
		return (1);
	if (ft_initialize_cmd_node(&node) == 0)
		return (0);
	subshell_cmd = ft_get_subshell(tokens, i);
	ft_add_argslist_cmd_node(node, ft_new_argslist(subshell_cmd));
	node->is_subshell = 1;
	(*i)++;
	while (tokens[*i] && (tokens[*i]->type & REDIR))
	{
		ft_add_redir(node, tokens, i);
		(*i)++;
	}
	if (tokens[*i] && (tokens[*i]->type & OPERATOR))
	{
		node->right_sep = tokens[*i]->type;
		(*i)++;
	}
	ft_add_back_cmd_node(cmd, node);
	return (1);
}

static int	ft_fill_cmd_node(t_cmd_node *node, t_token **tokens, int *i)
{
	while (tokens && tokens[*i] && (tokens[*i]->type == WORD
			|| (tokens[*i]->type & REDIR)))
	{
		if (tokens[*i]->type == WORD)
		{
			ft_add_argslist_cmd_node(node,
				ft_new_argslist(tokens[*i]->content));
			if (!node->argslist)
				return (0);
		}
		else if (tokens[*i]->type & REDIR)
			ft_add_redir(node, tokens, i);
		(*i)++;
	}
	return (1);
}

int	ft_create_cmd_node(t_cmd *cmd, t_token **tokens, int *i, int size)
{
	t_cmd_node	*node;
	int			out_status;

	if (*i >= size)
		return (1);
	if (tokens[*i]->type == IN_PARENTHESES)
	{
		if (ft_create_subshell(cmd, tokens, i) == 0)
			return (0);
		return (ft_create_cmd_node(cmd, tokens, i, size));
	}
	if (ft_initialize_cmd_node(&node) == 0 || ft_fill_cmd_node(node, tokens,
			i) == 0)
		return (0);
	if (tokens && tokens[*i] && (tokens[*i]->type & OPERATOR))
	{
		node->right_sep = tokens[*i]->type;
		(*i)++;
	}
	ft_add_back_cmd_node(cmd, node);
	out_status = ft_create_cmd_node(cmd, tokens, i, size);
	return (out_status);
}

t_cmd	*ft_create_cmd(t_token **tokens, int size)
{
	t_cmd	*cmd;
	int		i;
	int		out_status;

	i = 0;
	out_status = 0;
	cmd = ft_gc_malloc(1, sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->head = NULL;
	cmd->tail = NULL;
	cmd->size = 0;
	out_status = ft_create_cmd_node(cmd, tokens, &i, size);
	if (out_status == 0)
		return (NULL);
	return (cmd);
}

t_cmd	*ft_parsing(char *line)
{
	t_token	**tokens;
	t_cmd	*cmd;

	tokens = tokenize_line(line);
	if (!tokens)
		return (NULL);
	if (check_syntax(tokens) == 1)
		return (NULL);
	cmd = ft_create_cmd(tokens, ft_toktab_size(tokens));
	return (cmd);
}
