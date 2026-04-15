/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 19:11:48 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 13:57:27 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exec_built_in(t_cmd_node *cmd, t_env *env)
{
	int		ret;
	char	**args;

	if (!cmd || !cmd->argslist || !cmd->argslist->arg)
		return (0);
	args = argslist_to_args(cmd->argslist);
	if (!args)
		return (EXIT_FAILURE);
	ret = -1;
	if (ft_strcmp(args[0], "echo") == 0)
		ret = ft_echo(args);
	else if (ft_strcmp(args[0], "cd") == 0)
		ret = ft_cd(args, env);
	else if (ft_strcmp(args[0], "unset") == 0)
		ret = ft_unset(args, env);
	else if (ft_strcmp(args[0], "export") == 0)
		ret = ft_export(env, args);
	else if (ft_strcmp(args[0], "exit") == 0)
		ret = ft_exit(env, args);
	else if (ft_strcmp(args[0], "pwd") == 0)
		ret = ft_pwd();
	else if (ft_strcmp(args[0], "env") == 0)
		ret = ft_env(env);
	return (ret);
}
// si return -1 = a pas reussi a executer aucun

int	exec_simple(t_cmd_node *cmd, t_env *env, int *last_fd)
{
	int	pid;
	int	status;
	int	wpid;
	int	final_status;

	if (is_make_built_in(cmd) == 1 && *last_fd == -1)
		return (exec_make_built_in(cmd, env));
	pid = fork();
	if (pid == -1)
	{
		perror("minishell : fork");
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		ft_initiaze_signals_child();
		exec_child_simple(cmd, env, last_fd);
	}
	if (*last_fd > STDERR_FILENO)
		close(*last_fd);
	*last_fd = -1;
	final_status = 0;
	wpid = wait(&status);
	wait_all_children(wpid, pid, &final_status, status);
	return (final_status);
}

void	last_fd_error(char *error, int *last_fd)
{
	ft_putstr_fd("minishell : ", 2);
	perror(error);
	if (*last_fd > STDERR_FILENO)
		close(*last_fd);
	*last_fd = -1;
}

void	exec_pipe(t_cmd_node *cmd, t_env *env, int *last_fd)
{
	int	pid;
	int	pipefd[2];

	if (pipe(pipefd) == -1)
	{
		last_fd_error("pipe", last_fd);
		return ;
	}
	(ft_gc_fd(pipefd[0]), ft_gc_fd(pipefd[1]));
	pid = fork();
	if (pid == -1)
	{
		last_fd_error("fork", last_fd);
		close_both_pipes(pipefd);
		return ;
	}
	if (pid == 0)
	{
		ft_initiaze_signals_child();
		exec_child_pipe(cmd, env, last_fd, pipefd);
	}
	if (*last_fd > STDERR_FILENO)
		close(*last_fd);
	close(pipefd[1]);
	*last_fd = pipefd[0];
}

int	exec_minishell(t_cmd *top_cmd, t_env *env)
{
	t_cmd_node		*cmd;
	int				last_fd;
	t_token_type	last_sep;
	int				exit_status;

	if (init_exec_minishell(&last_fd, &last_sep, &exit_status) == 1 || !top_cmd
		|| !top_cmd->head)
		return (0);
	if (handle_heredoc(top_cmd, env) == 130)
		return (ft_update_env(env, "?", "130", 0), close_heredoc(top_cmd), 130);
	cmd = top_cmd->head;
	while (cmd)
	{
		if (skip_if_should(&cmd, &last_sep, &exit_status, &last_fd) == 1)
			continue ;
		(ft_expand(cmd, env), good_exec_cmd(cmd, env, &last_fd, &exit_status));
		ft_update_env(env, "?", ft_itoa(exit_status), 0);
		if (ft_quit(exit_status, cmd))
			break ;
		last_sep = cmd->right_sep;
		cmd = cmd->next;
	}
	close_heredoc(top_cmd);
	return (exit_status);
}

// dans exec simple
// exec_simple && et || -> si 1. builtin 2. Pas de pipe avant -> on fork pas.
// Sinon si builtin et pipe avant -> on fork