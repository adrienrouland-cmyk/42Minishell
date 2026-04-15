/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 12:55:09 by arouland          #+#    #+#             */
/*   Updated: 2026/02/28 11:23:45 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	init_exec_minishell(int *last_fd, t_token_type *last_sep, int *exit_status)
{
	*last_fd = -1;
	*last_sep = END;
	*exit_status = 0;
	return (0);
}

void	close_both_pipes_exit(int pipefd[2])
{
	close_both_pipes(pipefd);
	exit(1);
}

void	good_exec_cmd(t_cmd_node *cmd, t_env *env, int *last_fd,
		int *exit_status)
{
	if (cmd->right_sep == PIPE)
		exec_pipe(cmd, env, last_fd);
	else
		*exit_status = exec_simple(cmd, env, last_fd);
}

void	wait_all_children(int wpid, int pid, int *final_status, int status)
{
	while (wpid > 0)
	{
		if (wpid == pid)
			*final_status = get_exit_status(status);
		wpid = wait(&status);
	}
}

t_env_node	*ft_create_node_exit_env(char *exit_status)
{
	t_env_node	*dest;
	char		*var;

	var = ft_strdup("?");
	dest = ft_gc_malloc(1, sizeof(t_env_node));
	if (!dest)
		return (NULL);
	dest->key = var;
	dest->value = exit_status;
	dest->next = NULL;
	dest->is_export = 0;
	return (dest);
}
