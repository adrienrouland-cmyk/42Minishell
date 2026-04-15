/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 12:20:02 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 18:44:07 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

void	ft_determine_wildcards(int *i, char *arg, char *pos)
{
	int		len;
	char	*last_pos;

	i[0] = pos - arg;
	last_pos = ft_strrchr(arg, '*');
	i[1] = last_pos - arg;
	len = ft_strlen(arg);
	if (i[0] > 0)
		i[0] = 1;
	if (i[1] == len - 1)
		i[1] = 0;
	else
		i[1] = 1;
}

int	ft_verif_between_wildcards(char *file, char **split)
{
	int		i;
	int		len;
	char	*last_pos;
	int		pos_int;

	i = 1;
	last_pos = ft_strnstr(file, split[0], ft_strlen(file));
	if (!last_pos)
		return (1);
	while (split[i])
	{
		len = ft_strlen(split[i - 1]);
		pos_int = last_pos - file + len;
		last_pos = ft_strnstr(file + pos_int, split[i], ft_strlen(file
					+ pos_int));
		if (!last_pos)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_order_wildcards(char **split)
{
	char	*dest;
	int		i;

	if (!split)
		return (NULL);
	dest = NULL;
	i = 0;
	while (split[i])
	{
		dest = ft_strjoin(dest, split[i]);
		dest = ft_strjoin(dest, " ");
		i++;
	}
	return (dest);
}

char	**ft_add_files_wildcards(char **split, char *file)
{
	char	**dest;
	int		i;

	i = 0;
	while (split && split[i])
		i++;
	dest = ft_gc_malloc(i + 2, sizeof(char *));
	if (dest == NULL)
		return (NULL);
	i = 0;
	while (split && split[i])
	{
		dest[i] = split[i];
		i++;
	}
	dest[i] = file;
	dest[i + 1] = NULL;
	return (dest);
}

char	*ft_add_wildcards(char **files, char **split, int len, int i[2])
{
	char	*dest;
	char	**temp;
	int		j;

	j = 0;
	dest = NULL;
	temp = NULL;
	while (files && files[j] && split)
	{
		if ((i[0] == 1 && ft_strncmp(files[j], split[0],
					ft_strlen(split[0])) != 0) || (i[1] == 1
				&& ft_strcmp(files[j] + (ft_strlen(files[j])
						- ft_strlen(split[len - 1])), split[len - 1]) != 0)
			|| (split[0][0] != '.' && files[j][0] == '.')
			|| (ft_verif_between_wildcards(files[j], split) == 1))
		{
			j++;
			continue ;
		}
		temp = ft_add_files_wildcards(temp, files[j]);
		j++;
	}
	dest = ft_order_wildcards(temp);
	return (dest);
}
