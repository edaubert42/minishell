/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 11:19:15 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 20:43:18 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	add_cmd(t_cmd **cmd)
{
	t_cmd	*new_cmd;
	t_cmd	*cur;

	cur = *cmd;
	new_cmd = ft_calloc(1, sizeof(t_cmd));
	if (!new_cmd)
		return ;
	new_cmd->cmd_free = 0;
	new_cmd->args = NULL;
	new_cmd->infile.fd = -1;
	new_cmd->outfile.fd = -1;
	new_cmd->exit_code = 0;
	new_cmd->executed = 0;
	new_cmd->heredoc_delim = NULL;
	new_cmd->next = NULL;
	if (!*cmd)
		*cmd = new_cmd;
	else
	{
		while (cur->next)
			cur = cur->next;
		cur->next = new_cmd;
	}
}

void	init_cmd(t_cmd **cmd, t_token *token)
{
	int		pipe_count;

	*cmd = NULL;
	pipe_count = count_pipes(token) + 1;
	while (pipe_count > 0)
	{
		add_cmd(cmd);
		pipe_count--;
	}
}

void	add_path(t_cmd *cmd, t_prompt *prompt)
{
	t_cmd	*cur_cmd;

	cur_cmd = cmd;
	while (cur_cmd)
	{
		if (cur_cmd->args && cur_cmd->args[0])
			search_path(cur_cmd, prompt->env);
		cur_cmd = cur_cmd->next;
	}
}

void	define_cmds(t_prompt *prompt, t_token *token)
{
	t_cmd	*cur_cmd;
	t_token	*cur;

	if (!prompt || !token)
		return ;
	init_cmd(&prompt->cmd, token);
	init_args(&prompt->cmd, token);
	init_files(&prompt->cmd, token);
	cur = token;
	cur_cmd = prompt->cmd;
	while (cur)
	{
		if (cur->type == PIPE)
			cur_cmd = cur_cmd->next;
		else if (cur->type == FILE_IN_NAME || cur->type == FILE_OUT_NAME
			|| cur->type == FILE_APPEND_NAME || cur->type == HEREDOC_DELIM)
		{
			add_files_in_out(cur, cur_cmd, prompt);
			check_first_file_type(cur->type, cur_cmd);
		}
		else if (cur->value && *cur->value && cur->type == ARG)
			add_argument(cur_cmd, cur->value);
		cur = cur->next;
	}
	add_path(prompt->cmd, prompt);
}
