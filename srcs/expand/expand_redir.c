/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 16:07:34 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 18:38:36 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_replace_expand_redir(t_redir *arg, t_env *env, char *pos,
		int *dollar_lvl)
{
	int		i;
	char	*expand_arg;
	int		key_len;
	char	*temp;
	char	*temp_2;

	i = pos - arg->file;
	if (ft_expand_is_in_quote(arg->file, i, 1) == 1)
	{
		(*dollar_lvl)++;
		return ;
	}
	expand_arg = ft_get_env_value(pos + 1, env, &key_len);
	if (expand_arg)
	{
		temp_2 = ft_substr(arg->file, 0, i);
		temp = ft_strjoin("\"", expand_arg);
		temp = ft_strjoin(temp, "\"");
		temp = ft_strjoin(temp_2, temp);
		temp_2 = ft_substr(arg->file, i + key_len + 1, ft_strlen(arg->file) - (i
					+ key_len + 1));
		arg->file = ft_strjoin(temp, temp_2);
		return ;
	}
	return ;
}

void	ft_expand_redirs(t_cmd_node *node, t_env *env, int dollar_lvl)
{
	t_redir	*temp_redir;
	int		len;
	char	*pos;

	temp_redir = node->redirs;
	while (temp_redir)
	{
		pos = ft_strchr(temp_redir->file, '$');
		len = ft_strlen(temp_redir->file);
		while (temp_redir->file && pos && (pos - temp_redir->file) < len
			&& len > 1 && ft_strcmp(temp_redir->file, "\"$\"") != 0)
		{
			ft_replace_expand_redir(temp_redir, env, pos, &dollar_lvl);
			pos = ft_pos_expand(temp_redir->file, dollar_lvl);
		}
		temp_redir->file = ft_delete_quotes(temp_redir->file);
		temp_redir = temp_redir->next;
	}
}
