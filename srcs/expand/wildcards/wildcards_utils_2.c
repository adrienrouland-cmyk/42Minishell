/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_utils_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 13:26:15 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 13:12:17 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

char	**ft_add_file(char **files, char *file, int i)
{
	char	**new_files;
	int		j;

	j = 0;
	new_files = ft_gc_malloc(i + 2, sizeof(char *));
	if (!new_files)
		return (NULL);
	while (files && files[j])
	{
		new_files[j] = files[j];
		j++;
	}
	new_files[j] = ft_strdup(file);
	new_files[j + 1] = NULL;
	return (new_files);
}

void	ft_sort_files(char **files)
{
	int		i;
	char	*temp;

	i = 0;
	while (files && files[i] && files[i + 1])
	{
		if (ft_strcmp(files[i], files[i + 1]) > 0)
		{
			temp = files[i];
			files[i] = files[i + 1];
			files[i + 1] = temp;
			i = 0;
		}
		else
			i++;
	}
}

int	init_ft_get_files_directory(int *i, char ***files, DIR **dir,
		struct dirent **file)
{
	*i = 0;
	*files = NULL;
	*dir = opendir(".");
	if (!*dir)
		return (1);
	*file = readdir(*dir);
	return (0);
}
