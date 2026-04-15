/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 19:31:05 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 12:25:18 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	close_heredoc(t_cmd *top_cmd)
{
	t_cmd_node	*cmd;
	t_redir		*redirs;

	if (!top_cmd)
		return ;
	cmd = top_cmd->head;
	while (cmd)
	{
		redirs = cmd->redirs;
		while (redirs)
		{
			if (redirs->type == REDIR_HEREDOC)
			{
				if (redirs->file && redirs->heredoc_fd != -1)
				{
					close(redirs->heredoc_fd);
					redirs->heredoc_fd = -1;
				}
			}
			redirs = redirs->next;
		}
		cmd = cmd->next;
	}
}

void	perror_redir(char *file)
{
	ft_putstr_fd("minishell: ", 2);
	perror(file);
}

int	make_redir(t_redir *redirs, int *fd, int *target)
{
	if (redirs->type == REDIR_HEREDOC)
	{
		*fd = redirs->heredoc_fd;
		*target = STDIN_FILENO;
	}
	else if (redirs->type == REDIR_IN)
	{
		*fd = open(redirs->file, O_RDONLY);
		ft_gc_fd(*fd);
		*target = STDIN_FILENO;
	}
	else if (redirs->type == REDIR_OUT)
	{
		*fd = open(redirs->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		ft_gc_fd(*fd);
		*target = STDOUT_FILENO;
	}
	else if (redirs->type == REDIR_APPEND)
	{
		*fd = open(redirs->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		ft_gc_fd(*fd);
		*target = STDOUT_FILENO;
	}
	return (*target);
}

int	apply_redirections(t_redir *redirs)
{
	int	fd;
	int	target;

	while (redirs)
	{
		target = -1;
		fd = -1;
		if (!redirs->file)
			return (ft_putstr_fd("minishell: syntax error near unexpected token \
				`newline'\n", 2), 1);
		if (make_redir(redirs, &fd, &target) == -1 || fd == -1)
			return (perror_redir(redirs->file), 1);
		if (dup2(fd, target) == -1)
		{
			close(fd);
			return (perror_redir("dup2"), 1);
		}
		if (fd != -1)
			close(fd);
		redirs = redirs->next;
	}
	return (0);
}

void	close_both_pipes(int pipefd[2])
{
	close(pipefd[1]);
	close(pipefd[0]);
}
