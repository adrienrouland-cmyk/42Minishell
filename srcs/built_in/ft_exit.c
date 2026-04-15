/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 11:19:07 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 13:57:17 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

long	ft_atol_secure(const char *nptr, int *out)
{
	int		i;
	long	nb;
	int		negative;

	i = 0;
	negative = 1;
	nb = 0;
	while (nptr[i] && ft_is_space(nptr[i]) == 1)
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
		if (nptr[i++] == '-')
			negative = -1;
	if (!(nptr[i] >= '0' && nptr[i] <= '9'))
		return (*out = 0);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (ft_is_overflow(nb, nptr[i] - '0', negative) == 1)
			return (*out = 0);
		nb = nb * 10 + (nptr[i++] - 48);
	}
	while (nptr[i] && ft_is_space(nptr[i]) == 1)
		i++;
	if (nptr[i] != '\0')
		return (*out = 0);
	return (nb * negative);
}

void	ft_exit_no_args(char **last_status, int *exit_code, t_env *env)
{
	*last_status = ft_find_env_value("?", env);
	if (*last_status)
		*exit_code = ft_atoi(*last_status);
	else
		*exit_code = 0;
}

void	ft_exit_non_num(char **args, int *exit_code)
{
	char	*dest;

	dest = ft_strjoin("minishell: exit: ", args[1]);
	dest = ft_strjoin(dest, ": numeric argument required\n");
	ft_putstr_fd(dest, 2);
	*exit_code = 2;
}

int	ft_exit(t_env *env, char **args)
{
	int		exit_code;
	int		out;
	char	*last_status;

	if (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
		write(2, "exit\n", 5);
	out = 1;
	if (!args[1])
		ft_exit_no_args(&last_status, &exit_code, env);
	else
	{
		exit_code = ft_atol_secure(args[1], &out);
		if (out == 0)
			ft_exit_non_num(args, &exit_code);
		else if (tab_size(args) > 2)
		{
			ft_putstr_fd("minishell: exit: too many arguments\n", 2);
			return (EXIT_FAILURE);
		}
	}
	clear_history();
	ft_free_gc_fd();
	ft_free_gc();
	ft_free_env(env);
	exit(exit_code);
}
