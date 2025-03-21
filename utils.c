/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:44:36 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/exec.h"

void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

void	exit_error(t_cmd *cmd, char *msg)
{
	ft_putstr_fd(msg, 2);
	if (cmd && cmd->cmd_free == 0)
	{
		free_cmd(cmd);
		cmd->cmd_free = 1;
		free(cmd);
	}
	exit(EXIT_FAILURE);
}
