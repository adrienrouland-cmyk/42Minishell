/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 12:56:17 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 12:23:11 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exec_make_built_in(t_cmd_node *cmd, t_env *env)
{
	int	save_stdin;
	int	save_stdout;
	int	ret;

	save_stdin = dup(STDIN_FILENO);
	save_stdout = dup(STDOUT_FILENO);
	if (save_stdin == -1 || save_stdout == -1)
		return (EXIT_FAILURE);
	if (apply_redirections(cmd->redirs) == 1)
	{
		close(save_stdin);
		close(save_stdout);
		return (EXIT_FAILURE);
	}
	ret = exec_built_in(cmd, env);
	if (dup2(save_stdin, STDIN_FILENO) == -1)
		return (close(save_stdin), close(save_stdout), EXIT_FAILURE);
	if (dup2(save_stdout, STDOUT_FILENO) == -1)
		return (close(save_stdin), close(save_stdout), EXIT_FAILURE);
	close(save_stdin);
	close(save_stdout);
	return (ret);
}

void	exec_subshell(t_cmd_node *cmd, t_env *env)
{
	int		status;
	t_cmd	*new_cmd;

	new_cmd = ft_parsing(cmd->argslist->arg);
	if (!new_cmd)
	{
		ft_update_env(env, "?", "2", 0);
		return ;
	}
	status = exec_minishell(new_cmd, env);
	ft_child_exit(env, status);
}

void	exec_cmd(t_cmd_node *cmd, t_env *env)
{
	int		ret;
	char	**argv;

	if (cmd->is_subshell == 1)
		exec_subshell(cmd, env);
	else if (is_make_built_in(cmd) == 1 || is_read_built_in(cmd) == 1)
	{
		ret = exec_built_in(cmd, env);
		if (ret != -1)
			ft_child_exit(env, ret);
		ft_child_exit(env, 127);
	}
	else
	{
		argv = argslist_to_args(cmd->argslist);
		if (!argv || !argv[0])
			ft_child_exit(env, 0);
		execve_cmd(argv, t_env_to_char(env), env);
	}
	ft_free_env(env);
	ft_free_gc();
	exit(EXIT_FAILURE);
}

void	exec_child_pipe(t_cmd_node *cmd, t_env *env, int *last_fd,
		int pipefd[2])
{
	ft_initiaze_signals_child();
	if (*last_fd != -1)
	{
		if (dup2(*last_fd, STDIN_FILENO) == -1)
		{
			if (*last_fd > STDERR_FILENO)
				close(*last_fd);
			close_both_pipes(pipefd);
			ft_child_exit(env, 1);
		}
		if (*last_fd > STDERR_FILENO)
			close(*last_fd);
	}
	if (dup2(pipefd[1], STDOUT_FILENO) == -1)
	{
		close_both_pipes(pipefd);
		ft_child_exit(env, 1);
	}
	close_both_pipes(pipefd);
	if (apply_redirections(cmd->redirs) == 1)
		ft_child_exit(env, 1);
	exec_cmd(cmd, env);
	ft_child_exit(env, 127);
}

void	exec_child_simple(t_cmd_node *cmd, t_env *env, int *last_fd)
{
	if (*last_fd != -1)
	{
		if (dup2(*last_fd, STDIN_FILENO) == -1)
		{
			if (*last_fd > STDERR_FILENO)
				close(*last_fd);
			ft_child_exit(env, 1);
		}
		if (*last_fd > STDERR_FILENO)
			close(*last_fd);
	}
	if (*last_fd > STDERR_FILENO)
		ft_gc_fd(*last_fd);
	if (apply_redirections(cmd->redirs) == 1)
		ft_child_exit(env, 1);
	exec_cmd(cmd, env);
	ft_child_exit(env, 127);
}
