/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 08:42:54 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 12:23:56 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_free_env(t_env *env)
{
	t_env_node	*temp;
	t_env_node	*new_temp;

	temp = env->head;
	while (temp)
	{
		free(temp->key);
		free(temp->value);
		new_temp = temp->next;
		free(temp);
		temp = new_temp;
	}
}

void	ft_free_gc(void)
{
	t_garbage	**lst;
	t_garbage	*temp;
	t_garbage	*old_temp;

	lst = ft_gc_list();
	temp = *lst;
	while (temp)
	{
		old_temp = temp;
		temp = temp->next;
		free(old_temp->memory);
		free(old_temp);
	}
	*lst = NULL;
}

void	ft_free_gc_fd(void)
{
	t_garbage_fd	**lst;
	t_garbage_fd	*temp;
	t_garbage_fd	*next;

	lst = ft_gc_list_fd();
	temp = *lst;
	while (temp)
	{
		next = temp->next;
		close(temp->fd);
		free(temp);
		temp = next;
	}
	*lst = NULL;
}

void	ft_child_exit(t_env *env, int status)
{
	ft_free_env(env);
	ft_free_gc();
	_exit(status);
}
