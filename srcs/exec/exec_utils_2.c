/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 16:34:54 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 10:23:42 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*join_key_value(char *key, char *value)
{
	char	*tmp;
	char	*res;

	if (!key)
		return (NULL);
	tmp = ft_strjoin(key, "=");
	if (!tmp)
		return (NULL);
	if (!value)
		return (tmp);
	res = ft_strjoin(tmp, value);
	return (res);
}

char	**t_env_to_char(t_env *env_list)
{
	char		**envp;
	int			i;
	t_env_node	*env;

	if (!env_list)
		return (NULL);
	envp = ft_gc_malloc(env_list->size + 1, sizeof(char *));
	if (!envp)
		return (NULL);
	i = 0;
	env = env_list->head;
	while (env)
	{
		envp[i] = join_key_value(env->key, env->value);
		if (!envp[i])
			return (NULL);
		i++;
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}

int	get_exit_status(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (status);
}

int	skip_if_should(t_cmd_node **cmd, t_token_type *last_sep, int *exit_status,
		int *last_fd)
{
	if ((*last_sep == ANDIF && *exit_status != 0) || (*last_sep == ORIF
			&& *exit_status == 0))
	{
		*last_sep = (*cmd)->right_sep;
		(*cmd) = (*cmd)->next;
		if (*last_fd > STDERR_FILENO)
			close(*last_fd);
		*last_fd = -1;
		return (1);
	}
	return (0);
}
