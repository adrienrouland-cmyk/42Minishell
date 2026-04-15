/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 10:33:13 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 09:38:13 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include <sys/stat.h>

char	**make_path(char **envp)
{
	char	*path;
	char	**paths_tab;
	int		i;

	i = 0;
	path = NULL;
	while (envp && envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			path = envp[i] + 5;
		i++;
	}
	if (!path)
		return (NULL);
	paths_tab = ft_split_token(path, ':');
	return (paths_tab);
}

char	*make_cmd(char *path, char *cmd)
{
	char	*cmd_res;
	char	*slash_path;

	if (!path || !cmd)
		return (NULL);
	slash_path = ft_strjoin(path, "/");
	if (!slash_path)
		return (NULL);
	cmd_res = ft_strjoin(slash_path, cmd);
	return (cmd_res);
}

char	*valid_cmd(char *cmd, char **envp)
{
	int		i;
	char	*cmd_res;
	char	**paths_tab;

	if (!cmd)
		return (NULL);
	paths_tab = make_path(envp);
	if (!paths_tab)
		return (NULL);
	i = 0;
	while (paths_tab[i])
	{
		cmd_res = make_cmd(paths_tab[i], cmd);
		if (cmd_res && access(cmd_res, X_OK) == 0)
		{
			return (cmd_res);
		}
		i++;
	}
	return (NULL);
}

// stat renvoie 0 et remplie path_stat
// struct stat path_stat est un conteneur de metadata
// -> taille, permissions, date de creat/modif, type
// IS_DIR -> prend path_stat.st_mode qui contient type
// si dir -> renvoie 1

int	is_dir(char *path)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) != 0)
		return (0);
	return (S_ISDIR(path_stat.st_mode));
}

void	execve_cmd(char **args, char **envp, t_env *env)
{
	char	*cmd_res;
	int		save_errno;

	if (ft_strchr(args[0], '/'))
		cmd_res = ft_strdup(args[0]);
	else
		cmd_res = valid_cmd(args[0], envp);
	if (!cmd_res)
		cmd_not_found(args[0], args);
	if (is_dir(cmd_res))
	{
		ft_putendl_fd(" Is a directory", 2);
		ft_free_gc();
		ft_free_env(env);
		exit(126);
	}
	execve(cmd_res, args, envp);
	save_errno = errno;
	perror(args[0]);
	ft_free_gc();
	ft_free_env(env);
	if (save_errno == EACCES)
		exit(126);
	exit(127);
}
