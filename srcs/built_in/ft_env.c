/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 22:36:05 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 15:21:20 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env(t_env *env)
{
	t_env_node	*temp;

	if (!ft_find_env_value("PATH", env))
		return (ft_putstr_fd("minishell: env: No such file or directory\n", 2),
			127);
	temp = env->head;
	while (temp)
	{
		if (temp->is_export)
		{
			ft_putstr_fd(temp->key, 1);
			ft_putchar_fd('=', 1);
			ft_putstr_fd(temp->value, 1);
			ft_putchar_fd('\n', 1);
		}
		temp = temp->next;
	}
	return (EXIT_SUCCESS);
}
