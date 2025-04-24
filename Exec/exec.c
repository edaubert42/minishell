/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/24 17:57:59 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	execute(t_prompt *prompt)
{
	if (prompt->cmd_count == 1)
    {
		// printf("file error : %d\n", prompt->cmd->file_error);
		if (is_builtin(prompt->cmd) && !prompt->cmd->file_error)
        { 
			exec_builtin(prompt);
		}
        else if (!prompt->cmd->file_error)
        {  
			  exec_external(prompt->cmd, prompt);
		}
    }
    else if (prompt->cmd_count > 1)
    {
		prompt->pipes = create_pipes(prompt->cmd_count - 1);
    	prompt->exit_code = pipe_cmds(prompt);
        free_pipes(prompt->pipes, prompt->cmd_count - 1);
    }
}
