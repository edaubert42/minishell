/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/02 09:58:07 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	only_spaces_tab(char *str)
{
	int	i;

	i = 0;
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	if (str[i] == '\0')
		return (1);
	return (0);
}

void	exit_code(t_prompt *prompt)
{
	t_cmd	*cur_cmd;
	t_cmd	*last_executed;

	last_executed = NULL;
	if (!prompt->cmd || !prompt->cmd->args)
		return ;
	cur_cmd = prompt->cmd;
	while (cur_cmd)
	{
		if (!cur_cmd->executed || !last_executed)
			last_executed = cur_cmd;
		cur_cmd = cur_cmd->next;
	}
	if (last_executed)
		prompt->exit_code = last_executed->exit_code;
}

void	execute(t_prompt *prompt)
{
	setup_execution_signals();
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
		pipe_cmds(prompt);
		free_pipes(prompt->pipes, prompt->cmd_count - 1);
	}
	close_all_fd();
	exit_code(prompt);
	setup_interactive_signals();
}
