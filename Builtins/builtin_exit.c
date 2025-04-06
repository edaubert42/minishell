/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:04:28 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:13:56 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// Quitter proprement ton minishell
void	builtin_exit(t_cmd *cmd)
{
	int	code = 0;

	ft_putstr_fd("exit\n", 1);

	if (cmd->args[1])
	{
		if (!ft_isnumber(cmd->args[1]))
		{
			ft_putstr_fd("minishell: exit: numeric argument required\n", 2);
			exit(2);
		}
		if (cmd->args[2])
		{
			ft_putstr_fd("minishell: exit: too many arguments\n", 2);
			return;
		}
		code = ft_atoi(cmd->args[1]);
	}
	exit(code);
}
