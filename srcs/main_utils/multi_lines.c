/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multi_lines.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 12:59:43 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 14:02:57 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

extern volatile sig_atomic_t	g_signals;

char	*ft_reallocate_line(char *line, int *buffer)
{
	char	*dest;
	int		i;
	int		old_buffer;

	i = 0;
	old_buffer = *buffer;
	*buffer *= 2;
	dest = ft_gc_malloc(*buffer, sizeof(char));
	if (!dest)
		return (NULL);
	while (i < old_buffer)
	{
		dest[i] = line[i];
		i++;
	}
	return (dest);
}

static char	*ft_initialize_new_line(int *buffer, int *len, char *read_name)
{
	char	*line;

	g_signals = 2;
	if (isatty(STDIN_FILENO) == 1)
		ft_putstr_fd(read_name, 1);
	*buffer = 32;
	*len = 0;
	line = ft_gc_malloc(*buffer, sizeof(char));
	if (!line)
		return (NULL);
	return (line);
}

static int	ft_add_char_to_line(char **line, int *buffer, int *len, char c)
{
	if (*len + 1 == *buffer)
	{
		*line = ft_reallocate_line(*line, buffer);
		if (!*line)
			return (0);
	}
	(*line)[*len] = c;
	(*len)++;
	return (1);
}

char	*ft_read_new_line(char *read_name)
{
	char	*line;
	char	c;
	int		b[3];

	line = ft_initialize_new_line(&b[1], &b[0], read_name);
	if (!line)
		return (NULL);
	while (1)
	{
		if (g_signals == 1)
			return (NULL);
		b[2] = read(0, &c, 1);
		if (b[2] == 0 && b[0] > 0)
			break ;
		if (b[2] == 0 && b[0] == 0)
			return (g_signals = 3, NULL);
		if (b[2] < 0)
			return (NULL);
		if (c == '\n')
			break ;
		if (!ft_add_char_to_line(&line, &b[1], &b[0], c))
			return (NULL);
	}
	line[b[0]] = '\0';
	return (line);
}

// 	int		len == b[0]
// int		buffer == b[1]
// int		bytes == b[2]

char	*ft_multi_lines(char *line, t_env *env)
{
	char	*temp[2];

	g_signals = 2;
	temp[1] = ft_read_new_line("> ");
	if (!temp[1] && g_signals == 1)
		return (ft_update_env(env, "?", "130", 0), g_signals = 0, NULL);
	if (!temp[1] && g_signals == 3)
		return (g_signals = 0, ft_quit_main_multilines(line), ft_update_env(env,
				"?", "258", 0), NULL);
	temp[0] = line;
	line = ft_strjoin_readline(temp[0], temp[1]);
	g_signals = 0;
	return (line);
}
