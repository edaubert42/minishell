/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/27 19:05:53 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	execute(t_prompt *prompt)
{
	if (prompt->cmd_count == 1)
	{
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
