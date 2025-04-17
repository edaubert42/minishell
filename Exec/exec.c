/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/17 11:04:26 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	execute(t_prompt *prompt)
{
	// printf("DEBUG: execute: cmd_count = %d, cmd->args[0] = [%s]\n",
    //        prompt->cmd_count, prompt->cmd ? prompt->cmd->args[0] : "null");
    fflush(stdout);
    
    if (prompt->cmd_count == 1)
    {
        if (is_builtin(prompt->cmd))
            exec_builtin(prompt);
        else
            exec_external(prompt->cmd, prompt);
    }
    else if (prompt->cmd_count > 1)
    {
        prompt->pipes = create_pipes(prompt->cmd_count - 1);
        pipe_cmds(prompt);
        free_pipes(prompt->pipes, prompt->cmd_count - 1);
    }
}
