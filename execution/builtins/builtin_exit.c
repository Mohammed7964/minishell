/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omaezzem <omaezzem@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 05:58:14 by omaezzem          #+#    #+#             */
/*   Updated: 2025/06/19 09:01:05 by omaezzem         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_num(char *str)
{
	int	i;

	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i++;
	if (!str[i])
		return (FAILURE);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

static int	calculate_exit_code(long long exit_code, char *arg, t_cmd *data)
{
	int	modulo;

	if (exit_code == LLONG_MAX || exit_code > INT_MAX)
		handle_exit_error(data, arg, 255, 0);
	if (exit_code == LLONG_MIN || exit_code < INT_MIN)
		handle_exit_error(data, arg, 0, 0);
	if (exit_code > 255)
		modulo = exit_code % 256;
	else if (exit_code < 0)
		modulo = exit_code + 256;
	else
		modulo = exit_code;
	return (modulo);
}

static void	handle_single_cmd_exit(t_cmd *data, char **args)
{
	int			largs;
	long long	exit_code;

	largs = len_args(args);
	if (largs > 2 && is_num(args[1]))
		to_many_arg(data);
	else if (largs > 2 && !is_num(args[1]))
		handle_exit_error(data, args[1], 255, 0);
	else if (largs == 2)
	{
		if (is_num(args[1]) == FAILURE)
			handle_exit_error(data, args[1], 255, 0);
		exit_code = calculate_exit_code(ft_atoi(args[1]), args[1], data);
		data->ex_status = exit_code;
		ft_putstr_fd("exit\n", STDERR_FILENO);
		exit(exit_code);
	}
	else
	{
		ft_putstr_fd("exit\n", STDERR_FILENO);
		exit(data->ex_status);
	}
}

int	ft_exit(t_cmd *data, char **args, t_ctx *ctx)
{
	long long	exit_code;

	if (!args)
		return (1);
	if (ctx->numcmd <= 1)
		handle_single_cmd_exit(data, args);
	else
	{
		exit_code = calculate_exit_code(ft_atoi(args[1]), args[1], data);
		data->ex_status = exit_code;
	}
	return (data->ex_status);
}
