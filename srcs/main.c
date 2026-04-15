/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 15:58:44 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 14:57:08 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

volatile sig_atomic_t	g_signals = 0;

void	ft_exit_minishell(t_env *env)
{
	clear_history();
	ft_free_gc();
	ft_free_env(env);
	ft_free_gc_fd();
	exit(EXIT_SUCCESS);
}

void	ft_minishell(char *line, t_env *env)
{
	t_cmd	*cmd;

	(void)env;
	if (line[0] == '\0')
	{
		free(line);
		return ;
	}
	cmd = ft_parsing(line);
	if (!cmd)
	{
		ft_update_env(env, "?", "2", 0);
		ft_free_gc();
		return ;
	}
	exec_minishell(cmd, env);
	ft_initialize_signals_main();
	ft_free_gc();
	ft_free_gc_fd();
}

char	*ft_line(char **line, t_env *env)
{
	char	*temp;

	(void)env;
	if (isatty(STDIN_FILENO) == 1)
	{
		temp = readline("minishell$ ");
		if (temp)
			*line = ft_strdup(temp);
		else
			*line = temp;
	}
	else
		*line = ft_read_new_line("");
	return (*line);
}

static void	loop_minishell(t_env *env)
{
	char	*line;

	ft_initialize_signals_main();
	while (1)
	{
		if (!ft_line(&line, env))
			break ;
		while (ft_need_new_line(line) == 1)
		{
			line = ft_multi_lines(line, env);
			if (!line)
				break ;
		}
		if (!line)
		{
			if (g_signals == 3)
				break ;
			continue ;
		}
		if (is_empty(env, line))
			continue ;
		if (line[0] != '\0')
			add_history(line);
		ft_minishell(line, env);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_env	env;

	(void)argv;
	env = ft_initialize_env(envp);
	if (env.size == 0)
		return (EXIT_FAILURE);
	if (argc == 1)
		loop_minishell(&env);
	else
	{
		write(2, "Invalid arguments\n", 19);
		ft_free_env(&env);
		return (EXIT_FAILURE);
	}
	ft_free_env(&env);
	if (isatty(STDIN_FILENO))
		write(2, "exit\n", 5);
	return (EXIT_SUCCESS);
}
