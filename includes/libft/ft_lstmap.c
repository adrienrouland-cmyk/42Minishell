/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymo>                             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 14:13:15 by ymoumene          #+#    #+#             */
/*   Updated: 2025/11/15 12:51:20 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*lst_dst;
	t_list	*temp_dst;

	if (!f || !del)
	{
		return (NULL);
	}
	lst_dst = NULL;
	while (lst)
	{
		temp_dst = ft_lstnew(f(lst->content));
		if (!temp_dst)
		{
			ft_lstclear(&lst_dst, del);
			return (NULL);
		}
		ft_lstadd_back(&lst_dst, temp_dst);
		lst = lst->next;
	}
	return (lst_dst);
}
