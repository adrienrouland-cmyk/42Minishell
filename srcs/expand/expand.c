/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 11:36:44 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 13:23:29 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_get_env_value(char *key_start, t_env *env, int *key_len)
{
	t_env_node	*temp_env;
	char		*key;

	*key_len = 0;
	if (!key_start)
		return (NULL);
	key = ft_get_key(key_len, key_start);
	temp_env = env->head;
	while (temp_env)
	{
		if (ft_strcmp(temp_env->key, key) == 0)
			return (ft_strdup(temp_env->value));
		temp_env = temp_env->next;
	}
	key = ft_strdup("");
	if (!key)
		return (NULL);
	return (key);
}

void	ft_dispatch_expand(t_cmd_node *node, t_argslist *temp_arg, int out)
{
	t_argslist	*argslist;

	if (out == 0)
		return ;
	if (ft_strcmp(temp_arg->arg, "\"\"") == 0 || ft_strcmp(temp_arg->arg,
			"") == 0)
	{
		if (node->argslist == temp_arg)
		{
			node->argslist = temp_arg->next;
			return ;
		}
		argslist = node->argslist;
		while (argslist && argslist->next && argslist->next != temp_arg)
			argslist = argslist->next;
		if (argslist && argslist->next == temp_arg)
		{
			argslist->next = temp_arg->next;
			return ;
		}
	}
	else
		ft_dispatch_arg_expand(0, temp_arg, out);
}

int	ft_replace_expand(t_argslist *arg, t_env *env, char *pos, int *dollar_lvl)
{
	int		i;
	char	*expand_arg;
	int		key_len;

	i = pos - arg->arg;
	if (ft_expand_is_in_quote(arg->arg, i, 1) == 1)
	{
		(*dollar_lvl)++;
		return (0);
	}
	expand_arg = ft_get_env_value(pos + 1, env, &key_len);
	if (expand_arg && ft_expand_is_in_quote(arg->arg, i, 2) == 0)
	{
		arg->arg = ft_join_expand(expand_arg, i, key_len, arg->arg);
		return (1);
	}
	else if (expand_arg && ft_expand_is_in_quote(arg->arg, i, 2) == 1)
		arg->arg = ft_join_expand(expand_arg, i, key_len, arg->arg);
	return (0);
}

void	ft_expand_arg(t_cmd_node *node, t_env *env, int dollar_lvl)
{
	t_argslist	*temp_arg;
	int			len;
	char		*pos;
	int			out;

	temp_arg = node->argslist;
	if (node->is_subshell)
		return ;
	while (temp_arg)
	{
		out = 0;
		pos = ft_strchr(temp_arg->arg, '$');
		len = ft_strlen(temp_arg->arg);
		while (temp_arg->arg && pos && (pos - temp_arg->arg) < len && len > 1
			&& ft_strcmp(temp_arg->arg, "\"$\"") != 0)
		{
			out += ft_replace_expand(temp_arg, env, pos, &dollar_lvl);
			pos = ft_pos_expand(temp_arg->arg, dollar_lvl);
		}
		ft_dispatch_expand(node, temp_arg, out);
		ft_wildcards(temp_arg, env);
		temp_arg->arg = ft_delete_quotes(temp_arg->arg);
		temp_arg = temp_arg->next;
	}
}

void	ft_expand(t_cmd_node *node, t_env *env)
{
	int	dollar_lvl;

	dollar_lvl = 0;
	ft_expand_arg(node, env, dollar_lvl);
	ft_expand_redirs(node, env, dollar_lvl);
}
