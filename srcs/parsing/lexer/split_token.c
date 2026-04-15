/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:23:28 by arouland          #+#    #+#             */
/*   Updated: 2026/02/26 13:47:39 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

static int	count_words(const char *str, char c)
{
	int		i[3];
	char	quote;

	i[0] = 0;
	i[1] = 0;
	i[2] = 0;
	quote = '\0';
	while (str[i[0]])
	{
		if (is__quote(str[i[0]]) && quote == 0)
			quote = str[i[0]];
		else if (str[i[0]] == quote)
			quote = '\0';
		if (str[i[0]] != c && i[2] == 0 && is_spe(str, i[0]) == 0)
			ft_add_inword(i, 1);
		else if (is_spe(str, i[0]) > 0 && quote == '\0')
		{
			ft_add_inword(i, 0);
			i[0] = i[0] + is_spe(str, i[0]) - 1;
		}
		else if (str[i[0]] == c && quote == '\0')
			i[2] = 0;
		i[0]++;
	}
	return (i[1]);
}

static int	ft_size(int *x, const char *str, char c)
{
	int		y;
	char	quote;

	quote = '\0';
	while (str[*x] && str[*x] == c)
		(*x)++;
	y = *x;
	if (is_spe(str, y) > 0)
		return (is_spe(str, y));
	while (str[y] && (str[y] != c || quote != '\0'))
	{
		if (is__quote(str[y]) && quote == '\0')
			quote = str[y];
		else if (str[y] == quote && quote != '\0')
			quote = '\0';
		if (is_spe(str, y) > 0 && quote == '\0')
			break ;
		y++;
	}
	return (y - *x);
}

char	*make_word(char const *s, char c, int *x)
{
	char	*word;
	int		siz;
	int		j;
	int		len;

	siz = ft_size(x, s, c);
	word = ft_gc_malloc(siz + 1, sizeof(char));
	if (!word)
		return (NULL);
	j = 0;
	len = 0;
	while (len++ < siz)
	{
		word[j++] = s[*x];
		(*x)++;
	}
	word[j] = '\0';
	return (word);
}

char	**ft_split_token(char const *s, char c)
{
	char	**tab;
	int		i;
	int		x;
	int		nb_words;

	nb_words = count_words(s, c);
	tab = ft_gc_malloc(nb_words + 1, sizeof(char *));
	if (!tab)
		return (NULL);
	i = 0;
	x = 0;
	while (i < nb_words)
	{
		tab[i] = make_word(s, c, &x);
		if (!tab[i])
			return (NULL);
		i++;
	}
	tab[i] = NULL;
	return (tab);
}
