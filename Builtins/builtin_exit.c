/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 17:41:25 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 17:05:02 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	error_numeric_arg(char *str)
{
	ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
	ft_putstr_fd(str, STDERR_FILENO);
	ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
}

int	is_number(char *str, t_prompt *prompt)
{
	int	i;

	i = 0;
	(void)prompt;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]) || i > 19
			|| (i >= 19 && ft_strncmp(str, "-9223372036854775809", 20) >= 0)
			|| (i >= 18 && ft_strncmp(str, "9223372036854775808", 19) >= 0))
		{
			error_numeric_arg(str);
			free_all(prompt, NULL);
			exit(2);
		}
		i++;
	}
	return (1);
}

int	builtin_exit(t_cmd *cmd, t_prompt *prompt)
{
	long	exit_code;

	ft_putstr_fd("exit\n", STDOUT_FILENO);
	close_all_fd();
	if (!cmd->args[1])
	{
		free_all(prompt, NULL);
		exit(prompt->exit_code);
	}
	if (!is_number(cmd->args[1], prompt))
	{
		error_numeric_arg(cmd->args[1]);
		free_all(prompt, NULL);
		exit(255);
	}
	if (cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", STDERR_FILENO);
		cmd->exit_code = 1;
		return (1);
	}
	exit_code = ft_atoi(cmd->args[1]);
	free_all(prompt, NULL);
	exit((unsigned char)exit_code);
}
