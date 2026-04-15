/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 14:08:37 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 13:50:34 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_cd_oldpwd(char *old_pwd, t_env *env)
{
	char	*target_path;
	char	*tmp;

	tmp = ft_strdup(ft_find_env_value("OLDPWD", env));
	if (!tmp)
	{
		ft_putstr_fd("minishell: cd: OLDPWD not set\n", 2);
		free(old_pwd);
		return (EXIT_FAILURE);
	}
	target_path = ft_strdup(tmp);
	if (chdir(target_path) == -1)
	{
		perror("minishell: cd:");
		free(old_pwd);
		return (EXIT_FAILURE);
	}
	ft_update_env(env, "PWD", target_path, 1);
	write(1, target_path, ft_strlen(target_path));
	write(1, "\n", 1);
	ft_update_env(env, "OLDPWD", old_pwd, 1);
	return (0);
}

void	ft_cd_path(char *old_pwd, t_env *env)
{
	char	*new_pwd;

	new_pwd = getcwd(NULL, 0);
	if (new_pwd)
	{
		ft_update_env(env, "PWD", new_pwd, 1);
		free(new_pwd);
	}
	ft_update_env(env, "OLDPWD", old_pwd, 1);
}

int	ft_cd_home(char *old_pwd, t_env *env)
{
	char	*target_path;

	target_path = ft_strdup (ft_find_env_value("HOME", env));
	if (!target_path)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		free(old_pwd);
		return (EXIT_FAILURE);
	}
	if (chdir(target_path) == -1)
		return (perror("minishell: cd"), free(old_pwd), EXIT_FAILURE);
	ft_update_env(env, "PWD", ft_find_env_value("HOME", env), 1);
	ft_update_env(env, "OLDPWD", old_pwd, 1);
	return (0);
}

int	ft_cd(char **args, t_env *env)
{
	char	*old_pwd;

	if (tab_size(args) > 2)
		return (ft_putstr_fd("minishell: cd: too many arguments\n", 2), 1);
	old_pwd = getcwd(NULL, 0);
	if (args[1] == NULL)
	{
		if (ft_cd_home(old_pwd, env) == EXIT_FAILURE)
			return (EXIT_FAILURE);
	}
	else if (ft_strcmp(args[1], "-") == 0)
	{
		if (ft_cd_oldpwd(old_pwd, env) == EXIT_FAILURE)
			return (EXIT_FAILURE);
	}
	else
	{
		if (chdir(args[1]) == -1)
		{
			perror("minishell: cd:");
			return (free(old_pwd), EXIT_FAILURE);
		}
		ft_cd_path(old_pwd, env);
	}
	return (free(old_pwd), EXIT_SUCCESS);
}
