/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 23:40:49 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 14:00:04 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

extern volatile sig_atomic_t	g_signals;

char	*generate_heredoc_name(int heredoc_nb)
{
	char	*filename;
	char	*nb;

	nb = ft_itoa(heredoc_nb);
	filename = ft_strjoin("/tmp/heredoc_", nb);
	return (filename);
}

void	heredoc_loop(int fd, t_redir *redir, t_env *env, char *filename)
{
	char	*line;

	(void)filename;
	while (1)
	{
		line = ft_read_new_line("> ");
		if (!line)
		{
			if (g_signals == 3)
				ft_quit_heredoc(redir->file);
			break ;
		}
		if (ft_strcmp(line, redir->file) == 0)
			break ;
		expand_heredoc(&redir->file, &line, env);
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
	}
}

void	exec_heredoc(t_redir *redir, int *heredoc_nb, t_env *env)
{
	int		fd_write;
	int		fd_read;
	char	*filename;

	redir->heredoc_fd = -1;
	(*heredoc_nb)++;
	filename = generate_heredoc_name(*heredoc_nb);
	fd_write = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	ft_gc_fd(fd_write);
	if (fd_write == -1)
		return ;
	fd_read = open(filename, O_RDONLY);
	ft_gc_fd(fd_read);
	unlink(filename);
	heredoc_loop(fd_write, redir, env, NULL);
	close(fd_write);
	if (g_signals == 1 || g_signals == 3)
	{
		if (fd_read != -1)
			close(fd_read);
		redir->heredoc_fd = -1;
		return ;
	}
	redir->heredoc_fd = fd_read;
}

void	expand_heredoc(char **file, char **line, t_env *env)
{
	if (!is_quoted(*file))
		ft_expand_heredoc(line, env);
	else
		*file = ft_delete_quotes(*file);
}
// Si a juste une seule quote -> n'expand pas!

int	handle_heredoc(t_cmd *cmd_list, t_env *env)
{
	t_cmd_node	*cmd;
	t_redir		*current_redir;
	int			heredoc_nb;

	g_signals = 0;
	heredoc_nb = 0;
	cmd = cmd_list->head;
	ft_initialize_signals_heredoc();
	while (cmd && g_signals == 0)
	{
		current_redir = cmd->redirs;
		while (current_redir && g_signals == 0)
		{
			if (current_redir->type == REDIR_HEREDOC)
				exec_heredoc(current_redir, &heredoc_nb, env);
			current_redir = current_redir->next;
		}
		cmd = cmd->next;
	}
	ft_initialize_signals_main();
	if (g_signals == 1)
		return (130);
	return (0);
}
