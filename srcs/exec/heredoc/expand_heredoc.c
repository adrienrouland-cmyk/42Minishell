/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 15:21:24 by arouland          #+#    #+#             */
/*   Updated: 2026/02/27 17:58:42 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

char	*ft_get_key_heredoc(int *key_len, char *key_start)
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

char	*ft_get_env_value_heredoc(char *key_start, t_env *env, int *key_len)
{
	t_env_node	*temp_env;
	char		*key;

	*key_len = 0;
	if (!key_start)
		return (NULL);
	key = ft_get_key_heredoc(key_len, key_start);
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

void	ft_replace_expand_heredoc(char **line, t_env *env, char *pos)
{
	int		i;
	char	*expand_arg;
	int		key_len;
	char	*temp;
	char	*temp_2;

	i = pos - *line;
	expand_arg = ft_get_env_value_heredoc(pos + 1, env, &key_len);
	if (expand_arg)
	{
		temp_2 = ft_substr(*line, 0, i);
		temp = ft_strjoin(temp_2, expand_arg);
		temp_2 = ft_substr(*line, i + key_len + 1, ft_strlen(*line));
		*line = ft_strjoin(temp, temp_2);
	}
}
// len(*line) = longueur restante

void	ft_expand_heredoc(char **line, t_env *env)
{
	int	i;

	if (!line || !*line)
		return ;
	i = 0;
	while ((*line)[i])
	{
		if ((*line)[i] == '$' && (*line)[i + 1] && (ft_isalnum((*line)[i + 1])
				|| (*line)[i + 1] == '_' || (*line)[i + 1] == '?'))
		{
			ft_replace_expand_heredoc(line, env, &(*line)[i]);
			i = 0;
			continue ;
		}
		i++;
	}
}

int	is_quoted(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\'' || line[i] == '\"')
			return (1);
		i++;
	}
	return (0);
}
