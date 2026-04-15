/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 22:38:00 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 16:14:44 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_export_no_equal(t_env *env, char *arg)
{
	char	*key;
	char	*value;

	if (!ft_is_valid_key(arg))
		return (ft_export_error(arg));
	key = ft_strdup(arg);
	if (!key)
	{
		return (1);
	}
	value = ft_strdup("");
	if (!value)
		return (EXIT_FAILURE);
	ft_update_env(env, key, value, 0);
	return (EXIT_SUCCESS);
}

static int	ft_export_with_equal(t_env *env, char *arg, char *pos)
{
	char	*key;
	char	*value;

	key = ft_substr(arg, 0, (size_t)(pos - arg));
	if (!key)
		return (1);
	if (!ft_is_valid_key(key))
		return (ft_export_error(arg));
	value = ft_strdup(pos + 1);
	if (!value)
		return (1);
	ft_update_env(env, key, value, 1);
	return (EXIT_SUCCESS);
}

int	ft_exec_export(t_env *env, char *arg)
{
	char	*pos;

	if (!arg)
		return (1);
	pos = ft_strchr(arg, '=');
	if (!pos)
		return (ft_export_no_equal(env, arg));
	return (ft_export_with_equal(env, arg, pos));
}

void	ft_print_export(t_env *env)
{
	t_env_node	*temp;

	temp = env->head;
	while (temp)
	{
		if (ft_strcmp(temp->key, "?") != 0)
		{
			ft_putstr_fd("export ", 1);
			ft_putstr_fd(temp->key, 1);
			if (ft_strcmp(temp->value, ""))
				ft_putchar_fd('=', 1);
			ft_putstr_fd(temp->value, 1);
			ft_putchar_fd('\n', 1);
		}
		temp = temp->next;
	}
}

int	ft_export(t_env *env, char **args)
{
	int	i;
	int	status;
	int	temp_status;

	i = 1;
	status = 0;
	if (!args[1])
	{
		ft_print_export(env);
		return (0);
	}
	while (args[i])
	{
		temp_status = ft_exec_export(env, args[i]);
		if (temp_status != 0)
			status = 1;
		i++;
	}
	return (status);
}
