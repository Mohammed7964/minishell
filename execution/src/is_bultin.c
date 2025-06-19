/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_bultin.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omaezzem <omaezzem@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:51:16 by omaezzem          #+#    #+#             */
/*   Updated: 2025/06/19 03:17:56 by omaezzem         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	update_exit_status(int status, t_cmd *data)
{
	if (data->flg == 1)
		data->ex_status = 1;
	else if (WIFEXITED(status))
		data->ex_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		data->ex_status = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == 10)
			data->ex_status = 1;
	}
	else
		data->ex_status = 1;
	return (data->ex_status);
}

int	notpipe(t_cmd *data)
{
	if (!data || !data->cmd)
		return (0);
	if (!data->next)
		return (1);
	return (0);
}

int	ft_builtins(t_ctx *ctx, t_cmd *data)
{
	if (data->files && data->redirection && notpipe(data))
		ft_do_redirections(data->files, data->redirection,
			ctx->fdher, data);
	if (ft_strcmp(data->cmd[0], "echo") == 0)
		return ((data->ex_status = ft_echo(&data->cmd[0])),
			data->ex_status);
	else if (ft_strcmp(data->cmd[0], "cd") == 0)
		return ((data->ex_status = ft_cd(*ctx->env, data->cmd,
					*ctx->exp)), data->ex_status);
	else if (ft_strcmp(data->cmd[0], "pwd") == 0)
		return (data->ex_status = ft_pwd(*ctx->env), data->ex_status);
	else if (ft_strcmp(data->cmd[0], "export") == 0)
		return (data->ex_status = ft_export(*ctx->exp,
				*ctx->env, data->cmd), data->ex_status);
	else if (ft_strcmp(data->cmd[0], "env") == 0)
		return (data->ex_status = builtin_env(ctx->env, data->cmd),
			data->ex_status);
	else if (ft_strcmp(data->cmd[0], "exit") == 0)
		return (data->ex_status = ft_exit(data, data->cmd, ctx),
			data->ex_status);
	else if (ft_strcmp(data->cmd[0], "unset") == 0)
		return (data->ex_status = ft_unset(ctx->exp, ctx->env, data->cmd),
			data->ex_status);
	else
		return (data->ex_status);
}

int	is_builtin(char *args)
{
	if (args)
	{
		if (!ft_strcmp(args, "echo")
			|| !ft_strcmp(args, "export")
			|| !ft_strcmp(args, "env")
			|| !ft_strcmp(args, "unset")
			|| !ft_strcmp(args, "exit")
			|| !ft_strcmp(args, "pwd")
			|| !ft_strcmp(args, "cd"))
			return (1);
	}
	return (0);
}
