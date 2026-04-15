/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 08:26:04 by ymoumene          #+#    #+#             */
/*   Updated: 2026/03/01 14:38:21 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_pwd(void)
{
	char	*dest;
	char	*error;

	dest = getcwd(NULL, 0);
	if (!dest)
	{
		error = ft_strjoin("pwd: error retrieving current directory: getcwd: ",
				"cannot access parent directories:");
		error = ft_strjoin(error, " No such file or directory\n");
		ft_putstr_fd(error, 2);
		return (EXIT_FAILURE);
	}
	ft_putstr_fd(dest, 1);
	write(1, "\n", 1);
	free(dest);
	return (EXIT_SUCCESS);
}
