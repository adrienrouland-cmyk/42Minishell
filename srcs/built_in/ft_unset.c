/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 14:08:41 by arouland          #+#    #+#             */
/*   Updated: 2026/02/28 14:02:21 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_env_node	*get_to_up(char *key, t_env *env)
{
	t_env_node	*node;
	t_env_node	*to_up;

	node = env->head;
	to_up = NULL;
	while (node)
	{
		if (ft_strcmp(key, node->key) == 0)
		{
			to_up = node->next;
		}
		node = node->next;
	}
	return (to_up);
}

void	free_env_node(t_env_node *node)
{
	if (!node)
		return ;
	if (node->key)
		free(node->key);
	if (node->value)
		free(node->value);
	free(node);
}

int	unset_head(t_env_node **tmp_to_del, t_env *env, t_env_node *node)
{
	*tmp_to_del = env->head;
	env->head = node->next;
	if (env->head == NULL)
		env->tail = NULL;
	free_env_node(*tmp_to_del);
	env->size--;
	return (EXIT_SUCCESS);
}

int	exec_unset(char *key, t_env *env)
{
	t_env_node	*node;
	t_env_node	*tmp_to_del;
	t_env_node	*to_up;

	if (!key || !env || !env->head)
		return (EXIT_FAILURE);
	to_up = get_to_up(key, env);
	node = env->head;
	if (node && ft_strcmp(node->key, key) == 0)
		return (unset_head(&tmp_to_del, env, node));
	while (node)
	{
		if (node->next && ft_strcmp(node->next->key, key) == 0)
		{
			tmp_to_del = node->next;
			node->next = to_up;
			if (node->next == NULL)
				env->tail = node;
			free_env_node(tmp_to_del);
			env->size--;
			return (0);
		}
		node = node->next;
	}
	return (0);
}

int	ft_unset(char **args, t_env *env)
{
	int	i;
	int	status;

	i = 1;
	status = 0;
	while (args[i])
	{
		status = exec_unset(args[i], env);
		i++;
	}
	return (status);
}
