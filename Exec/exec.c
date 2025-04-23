/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/23 15:44:44 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	execute(t_prompt *prompt)
{
	if (prompt->cmd_count == 1)
    {
        if (is_builtin(prompt->cmd))
        { 
			// printf("nb de commande : %d\n", prompt->cmd_count);
			exec_builtin(prompt);
		}
        else
        {  
			  exec_external(prompt->cmd, prompt);
		}
    }
    else if (prompt->cmd_count > 1)
    {
		printf("nb de commande : %d\n", prompt->cmd_count);
		prompt->pipes = create_pipes(prompt->cmd_count - 1);
        pipe_cmds(prompt);
        free_pipes(prompt->pipes, prompt->cmd_count - 1);
    }
}
