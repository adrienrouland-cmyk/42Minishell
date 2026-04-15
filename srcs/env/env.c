/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 12:05:05 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 12:21:40 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_add_back_env(t_env *dest, t_env_node *new)
{
	if (!dest->head)
	{
		dest->head = new;
		dest->tail = new;
	}
	else
	{
		dest->tail->next = new;
		dest->tail = new;
	}
	dest->size++;
}

t_env_node	*ft_create_node_env(char *key, char *value, int i)
{
	t_env_node	*dest;

	dest = malloc(sizeof(t_env_node));
	if (!dest)
		return (NULL);
	dest->key = ft_strdup_env(key);
	dest->value = ft_strdup_env(value);
	dest->next = NULL;
	dest->is_export = i;
	return (dest);
}

void	ft_update_env(t_env *env, char *key, char *value, int i)
{
	t_env_node	*temp;

	temp = env->head;
	while (temp && ft_strcmp(key, temp->key) != 0)
		temp = temp->next;
	if (temp)
	{
		free(temp->value);
		temp->value = ft_strdup_env(value);
		temp->is_export = i;
	}
	else
	{
		temp = ft_create_node_env(key, value, i);
		if (!temp)
			return ;
		ft_add_back_env(env, temp);
	}
}

static t_env_node	*ft_create_node_env_start(char *env, int i)
{
	char		**split;
	int			j;
	t_env_node	*dest;

	j = 0;
	split = ft_split_env(env);
	while (split && split[j])
		j++;
	if (j != 2)
		return (NULL);
	dest = ft_create_node_env(split[0], split[1], i);
	free(split[0]);
	free(split[1]);
	free(split);
	return (dest);
}

t_env	ft_initialize_env(char **envp)
{
	int			i;
	t_env		dest;
	t_env_node	*temp;

	i = 0;
	temp = NULL;
	dest.size = 0;
	dest.head = NULL;
	dest.tail = NULL;
	while (envp[i])
	{
		temp = ft_create_node_env_start(envp[i], 1);
		if (!temp)
			return (ft_free_env(&dest), dest);
		ft_add_back_env(&dest, temp);
		i++;
	}
	ft_update_env(&dest, "?", "0", 0);
	return (dest);
}
