/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 10:30:28 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 14:38:03 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_make_built_in(t_cmd_node *cmd)
{
	if (!cmd || cmd->is_subshell == 1 || !cmd->argslist || !cmd->argslist->arg)
		return (0);
	if (ft_strcmp(cmd->argslist->arg, "cd") == 0)
		return (1);
	else if (ft_strcmp(cmd->argslist->arg, "export") == 0)
		return (1);
	else if (ft_strcmp(cmd->argslist->arg, "unset") == 0)
		return (1);
	else if (ft_strcmp(cmd->argslist->arg, "exit") == 0)
		return (1);
	return (0);
}

int	is_read_built_in(t_cmd_node *cmd)
{
	if (!cmd || !cmd->argslist || !cmd->argslist->arg)
		return (0);
	if (ft_strcmp(cmd->argslist->arg, "echo") == 0)
		return (1);
	else if (ft_strcmp(cmd->argslist->arg, "pwd") == 0)
		return (1);
	else if (ft_strcmp(cmd->argslist->arg, "env") == 0)
		return (1);
	return (0);
}

char	**argslist_to_args(t_argslist *argslist)
{
	int			i;
	t_argslist	*temp;
	char		**args;

	i = 0;
	if (!argslist)
		return (NULL);
	temp = argslist;
	while (temp && ++i)
		temp = temp->next;
	args = ft_gc_malloc(i + 1, sizeof(char *));
	if (!args)
		return (NULL);
	i = 0;
	while (argslist)
	{
		if (argslist->arg)
			args[i++] = ft_strdup(argslist->arg);
		else
			args[i++] = ft_strdup("");
		argslist = argslist->next;
	}
	args[i] = NULL;
	return (args);
}

void	cmd_not_found(char *cmd, char **args)
{
	char	*dest;

	(void)args;
	dest = ft_strjoin(cmd, ": command not found\n");
	ft_putstr_fd(dest, 2);
	ft_free_gc();
	exit(127);
}
