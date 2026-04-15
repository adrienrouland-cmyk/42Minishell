/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 16:10:06 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 13:41:51 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_get_key(int *key_len, char *key_start)
{
	int		i;
	char	*dest;

	i = 0;
	if (key_start[0] == '?')
	{
		dest = ft_strdup("?");
		*key_len = 1;
		return (dest);
	}
	while (key_start[i] && (ft_isalnum(key_start[i]) || key_start[i] == '_'))
		i++;
	dest = ft_substr(key_start, 0, i);
	if (!dest)
		return (NULL);
	*key_len = i;
	return (dest);
}

void	ft_dispatch_arg(int i, t_argslist *arg, int out)
{
	char		**split;
	t_argslist	*temp;
	t_argslist	*next;

	if (out == 0)
		return ;
	split = ft_split(arg->arg, ' ');
	if (!split)
		return ;
	arg->arg = split[0];
	next = arg->next;
	while (split && split[i])
	{
		temp = ft_gc_malloc(1, sizeof(t_argslist));
		if (!temp)
			return ;
		temp->arg = split[i];
		temp->next = next;
		arg->next = temp;
		arg = temp;
		i++;
	}
	arg->next = next;
}

int	ft_choose_first_arg(char **split, t_argslist *arg)
{
	int	i;
	int	j;

	i = 0;
	while (split[i])
	{
		j = 0;
		while (split[i][j] && (split[i][j] == 34 || split[i][j] == 39
			|| split[i][j] == 32 || split[i][j] == '\0'))
			j++;
		if (split[i][j])
			break ;
		i++;
	}
	if (split[i])
	{
		arg->arg = split[i];
		return (i + 1);
	}
	else
		arg->arg = ft_strdup("");
	return (i);
}

void	ft_dispatch_arg_expand(int i, t_argslist *arg, int out)
{
	char		**split;
	t_argslist	*temp;
	t_argslist	*next;

	if (out == 0)
		return ;
	split = ft_split(arg->arg, 32);
	if (!split)
		return ;
	i = ft_choose_first_arg(split, arg);
	next = arg->next;
	while (split && split[i])
	{
		temp = ft_gc_malloc(1, sizeof(t_argslist));
		if (!temp)
			return ;
		temp->arg = split[i];
		temp->next = next;
		arg->next = temp;
		arg = temp;
		i++;
	}
	arg->next = next;
}

char	*ft_join_expand(char *expand_arg, int i, int key_len, char *arg)
{
	char	*temp;
	char	*temp_2;

	temp_2 = ft_substr(arg, 0, i);
	temp = ft_strjoin("\"", expand_arg);
	temp = ft_strjoin(temp, "\"");
	temp = ft_strjoin(temp_2, temp);
	temp_2 = ft_substr(arg, i + key_len + 1, ft_strlen(arg) - (i + key_len
				+ 1));
	return (ft_strjoin(temp, temp_2));
}
