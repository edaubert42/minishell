/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 17:41:25 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 12:07:50 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/builtin_ed.h"

void	error_numeric_arg(char *str)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(str, STDERR_FILENO);
	ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
}

int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
		{
			error_numeric_arg(str);
			return (0);
		}
		i++;
	}
	return (1);
}

int	builtin_exit(t_cmd *cmd, char **env)
{
	long	exit_code;

	ft_putstr_fd("exit\n", STDERR_FILENO);
	if (!cmd->args[1])
		exit(1);
	if (!is_number(cmd->args[1]))
	{
		// g_status = 2;
		return (1);
	}
	exit_code = ft_atoi(cmd->args[1]);
	if (cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
		ft_putstr_fd("too many arguments\n", STDERR_FILENO);
		// g_status = 1;
		return (1);
	}
	free_cmds(cmd);
	free_tab(env);
	exit((unsigned char)exit_code);
	return (0);
}
