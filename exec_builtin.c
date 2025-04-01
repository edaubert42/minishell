/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:27:37 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/01 16:43:24 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

void	exec_cmds(t_prompt *prompt)
{
	char	*cmd;
	
	cmd = prompt->cmd->args[0];
	if (ft_strncmp(cmd, "echo", 4) == 0)
		builtin_echo(prompt->cmd);
}