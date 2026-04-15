/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 18:27:35 by arouland          #+#    #+#             */
/*   Updated: 2026/02/26 09:14:23 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_toktab_size(t_token **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		i++;
	return (i);
}

int	ft_initialize_cmd_node(t_cmd_node **node)
{
	*node = ft_gc_malloc(1, sizeof(t_cmd_node));
	if (!*node)
		return (0);
	(*node)->next = NULL;
	(*node)->is_subshell = 0;
	(*node)->argslist = NULL;
	(*node)->redirs = NULL;
	(*node)->right_sep = END;
	return (1);
}

void	ft_inialize_cmd(t_cmd *cmd)
{
	cmd->head = NULL;
	cmd->tail = NULL;
	cmd->size = 0;
}

void	ft_add_argslist_cmd_node(t_cmd_node *node, t_argslist *dest)
{
	t_argslist	*temp;

	if (!node || !dest)
		return ;
	if (!node->argslist)
	{
		node->argslist = dest;
		return ;
	}
	temp = node->argslist;
	while (temp->next)
		temp = temp->next;
	temp->next = dest;
}

t_argslist	*ft_new_argslist(char *arg)
{
	t_argslist	*new;

	new = ft_gc_malloc(1, sizeof(t_argslist));
	if (!new)
		return (NULL);
	new->arg = ft_strdup(arg);
	new->next = NULL;
	return (new);
}
