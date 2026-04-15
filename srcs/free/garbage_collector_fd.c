/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector_fd.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 18:47:18 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 12:24:09 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_garbage_fd	**ft_gc_list_fd(void)
{
	static t_garbage_fd	*lst = NULL;

	return (&lst);
}

t_garbage_fd	*ft_new_node_gc_fd(int fd)
{
	t_garbage_fd	*dest;

	dest = malloc(sizeof(t_garbage_fd));
	if (!dest)
		return (NULL);
	dest->fd = fd;
	dest->next = NULL;
	return (dest);
}

void	ft_gc_fd(int fd)
{
	t_garbage_fd	**lst;
	t_garbage_fd	*temp;
	t_garbage_fd	*new;

	if (fd == -1)
		return ;
	lst = ft_gc_list_fd();
	new = ft_new_node_gc_fd(fd);
	if (!new)
		return ;
	temp = *lst;
	if (!temp)
	{
		*lst = new;
		return ;
	}
	while (temp->next)
		temp = temp->next;
	temp->next = new;
}
