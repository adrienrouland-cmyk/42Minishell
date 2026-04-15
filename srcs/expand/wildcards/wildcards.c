/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 14:12:22 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 13:11:42 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

char	**ft_get_files_directory(void)
{
	char			**files;
	DIR				*dir;
	struct dirent	*file;
	int				i;

	if (init_ft_get_files_directory(&i, &files, &dir, &file) == 1)
		return (NULL);
	while (file != NULL)
	{
		if (ft_strcmp(file->d_name, "*") == 0)
		{
			files = ft_add_file(files, "'*'", i);
			file = readdir(dir);
			continue ;
		}
		files = ft_add_file(files, file->d_name, i);
		if (!files)
			return (closedir(dir), NULL);
		file = readdir(dir);
		i++;
	}
	closedir(dir);
	return (files);
}

char	*ft_add_wildcards_0(char **files)
{
	int		i;
	char	*temp;
	char	*dest;

	dest = NULL;
	i = 0;
	while (files && files[i])
	{
		if (files[i][0] == '.')
		{
			i++;
			continue ;
		}
		temp = ft_strjoin(dest, files[i]);
		dest = ft_strjoin(temp, " ");
		i++;
	}
	return (dest);
}

char	*ft_get_wildcards(char *arg, int i[2])
{
	char	**split;
	char	**files;
	char	*dest;
	int		len;

	len = 0;
	dest = NULL;
	split = ft_split(arg, '*');
	if (!split)
		return (NULL);
	while (split[len])
		len++;
	files = ft_get_files_directory();
	if (len == 0)
		dest = ft_add_wildcards_0(files);
	else
		dest = ft_add_wildcards(files, split, len, i);
	return (dest);
}

int	ft_replace_wildcards(t_argslist *arg, char *pos)
{
	int		i[2];
	char	*wildcards_arg;

	i[0] = pos - arg->arg;
	if (ft_expand_is_in_quote(arg->arg, i[0], 1) == 1)
		return (0);
	ft_determine_wildcards(i, arg->arg, pos);
	if (ft_expand_is_in_quote(arg->arg, i[0], 1) == 1
		|| ft_expand_is_in_quote(arg->arg, i[0], 2) == 1)
		return (0);
	wildcards_arg = ft_get_wildcards(arg->arg, i);
	if (wildcards_arg)
	{
		arg->arg = wildcards_arg;
		return (1);
	}
	return (0);
}

void	ft_wildcards(t_argslist *arg, t_env *env)
{
	int		out;
	int		len;
	int		i;
	char	*pos;

	(void)env;
	if (!arg || !arg->arg)
		return ;
	pos = ft_strchr(arg->arg, '*');
	len = ft_strlen(arg->arg);
	i = 1;
	if (arg->arg && pos && (pos - arg->arg) < len)
	{
		out = ft_replace_wildcards(arg, pos);
		ft_dispatch_arg(i, arg, out);
	}
}
