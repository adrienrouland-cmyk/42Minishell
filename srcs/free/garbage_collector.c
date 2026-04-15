/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 08:48:06 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/25 16:13:14 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_garbage	**ft_gc_list(void)
{
	static t_garbage	*lst = NULL;

	return (&lst);
}

t_garbage	*ft_new_node_gc(void *memory)
{
	t_garbage	*dest;

	dest = malloc(sizeof(t_garbage));
	if (!dest)
		return (NULL);
	dest->memory = memory;
	dest->next = NULL;
	return (dest);
}

void	*ft_gc_malloc(size_t size, size_t nbytes)
{
	t_garbage	**lst;
	t_garbage	*temp;
	t_garbage	*new;
	void		*memory;

	memory = ft_calloc(nbytes, size);
	if (!memory)
		return (NULL);
	new = ft_new_node_gc(memory);
	if (!new)
		return (free(memory), NULL);
	lst = ft_gc_list();
	temp = *lst;
	if (!temp)
		*lst = new;
	else
	{
		while (temp->next)
			temp = temp->next;
		temp->next = new;
	}
	return (memory);
}
