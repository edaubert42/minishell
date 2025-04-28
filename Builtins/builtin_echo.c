/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 10:28:34 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/28 12:26:16 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	only_n(char *str)
{
	int	i;

	if (ft_strncmp(str, "-n", 2) != 0)
		return (0);
	i = 2;
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	builtin_echo(t_cmd *cmd, t_prompt *prompt)
{
	int	i;
	int	n_option;

	n_option = 0;
	i = 1;
	while (cmd->args[i] && only_n(cmd->args[i]))
	{
		n_option = 1;
		i++;
	}
	i = 0;
	while (cmd->args[++i])
	{
		ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
		if (cmd->args[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
	}
	if (!n_option)
		ft_putchar_fd('\n', STDOUT_FILENO);
	prompt->exit_code = 0;
	return (0);
}
