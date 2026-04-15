/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 11:30:21 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/26 09:15:10 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_add_back_cmd_node(t_cmd *cmd, t_cmd_node *dest)
{
	if (!cmd->head)
	{
		cmd->head = dest;
		cmd->tail = dest;
	}
	else
	{
		cmd->tail->next = dest;
		cmd->tail = dest;
	}
	cmd->size++;
}

char	*ft_get_subshell(t_token **tab, int *i)
{
	int		level;
	char	*tmp;
	char	*subshell_cmd;

	level = 1;
	subshell_cmd = ft_strdup("");
	while (tab[++(*i)])
	{
		if (tab[*i]->type == IN_PARENTHESES)
			level++;
		else if (tab[*i]->type == OUT_PARENTHESES)
			level--;
		if (level == 0)
			break ;
		if (subshell_cmd[0])
		{
			tmp = ft_strjoin(subshell_cmd, " ");
			subshell_cmd = tmp;
		}
		tmp = ft_strjoin(subshell_cmd, tab[*i]->content);
		subshell_cmd = tmp;
	}
	return (subshell_cmd);
}

void	ft_add_back_redir(t_cmd_node *node, t_redir *dst)
{
	t_redir	*temp;

	if (!node->redirs)
	{
		node->redirs = dst;
		return ;
	}
	temp = node->redirs;
	while (temp->next)
		temp = temp->next;
	temp->next = dst;
}

void	ft_add_redir(t_cmd_node *node, t_token **tokens, int *i)
{
	t_redir	*dest;

	dest = ft_gc_malloc(1, sizeof(t_redir));
	if (!dest)
		return ;
	dest->type = tokens[*i]->type;
	if (tokens[*i + 1] && tokens[*i + 1]->type == WORD)
		dest->file = ft_strdup(tokens[*i + 1]->content);
	else
		dest->file = NULL;
	dest->next = NULL;
	ft_add_back_redir(node, dest);
	(*i)++;
}
