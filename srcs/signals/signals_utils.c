/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 14:05:59 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 12:20:17 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

extern volatile sig_atomic_t	g_signals;

static void	ft_write_cmd_signals(t_cmd_node *node)
{
	t_argslist	*temp;

	temp = node->argslist;
	while (temp)
	{
		ft_putstr_fd(temp->arg, 1);
		ft_putchar_fd(' ', 1);
		temp = temp->next;
	}
}

int	ft_quit(int exit_status, t_cmd_node *cmd)
{
	if (WIFEXITED(exit_status) && WEXITSTATUS(exit_status) == SIGQUIT)
	{
		ft_putstr_fd("Quit (core dumped) ", 2);
		ft_write_cmd_signals(cmd);
		ft_putstr_fd("\n", 2);
		return (1);
	}
	return (0);
}

void	ft_quit_heredoc(char *file)
{
	char	*line;

	line = ft_strdup("");
	if (isatty(STDIN_FILENO) == 1)
		line = ft_strjoin(line, "\n");
	line = ft_strjoin(line, "minishell: warning: here-document");
	line = ft_strjoin(line, " delimited by end-of-file (wanted `");
	line = ft_strjoin(line, file);
	line = ft_strjoin(line, "')\n");
	ft_putstr_fd(line, 2);
	g_signals = 0;
}

void	ft_quit_main_multilines(char *line)
{
	char	*dest;

	dest = ft_strdup("\nminishell: unexpected EOF while looking for matching '");
	dest = ft_strjoin(dest, ft_search_matching(line));
	dest = ft_strjoin(dest, "'\n");
	ft_putstr_fd(dest, 2);
}
