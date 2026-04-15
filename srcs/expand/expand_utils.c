/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 19:47:09 by ymoumene          #+#    #+#             */
/*   Updated: 2026/02/28 16:10:18 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_pos_expand(char *arg, int dollar_lvl)
{
	char	*pos;
	char	*new_pos;
	int		i;

	i = 0;
	new_pos = arg;
	while (i <= dollar_lvl)
	{
		pos = ft_strchr(new_pos, '$');
		if (pos)
			new_pos = pos + 1;
		i++;
	}
	return (pos);
}

int	ft_expand_is_in_quote(char *arg, int i, int quote_lvl)
{
	int	quote[2];
	int	j;

	quote[0] = 1;
	quote[1] = 1;
	j = 0;
	while (j < i)
	{
		if (arg[j] == 39 && quote[1] == 1)
			quote[0] *= -1;
		if (arg[j] == 34 && quote[0] == 1)
			quote[1] *= -1;
		j++;
	}
	if (quote_lvl == 1)
	{
		if (quote[0] == -1)
			return (1);
	}
	if (quote_lvl == 2)
	{
		if (quote[1] == -1)
			return (1);
	}
	return (0);
}

int	ft_strlen_delete_quotes(char *arg)
{
	int	len;
	int	i;
	int	single_quote;
	int	double_quote;

	len = 0;
	i = 0;
	single_quote = 1;
	double_quote = 1;
	while (arg[i])
	{
		if (arg[i] == 39 && double_quote == 1)
			single_quote *= -1;
		else if (arg[i] == 34 && single_quote == 1)
			double_quote *= -1;
		else
			len++;
		i++;
	}
	return (len);
}

char	*ft_delete_quotes(char *arg)
{
	int		len;
	int		i[2];
	int		quote[2];
	char	*dest;

	len = ft_strlen_delete_quotes(arg);
	dest = ft_gc_malloc(len + 1, sizeof(char));
	if (!dest)
		return (NULL);
	quote[0] = 1;
	quote[1] = 1;
	i[0] = 0;
	i[1] = 0;
	while (arg[i[0]])
	{
		if (arg[i[0]] == 39 && quote[1] == 1)
			quote[0] *= -1;
		else if (arg[i[0]] == 34 && quote[0] == 1)
			quote[1] *= -1;
		else
			dest[i[1]++] = arg[i[0]];
		i[0]++;
	}
	dest[i[1]] = '\0';
	return (dest);
}
