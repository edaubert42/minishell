/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 11:19:15 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 00:09:37 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	check_first_file_type(int type, t_cmd *cmd)
{

    if (!cmd->first_file_type)
    {
        if (type == FILE_IN_NAME)
            cmd->first_file_type = 1;
        else if (type == FILE_OUT_NAME || type == FILE_APPEND_NAME)
            cmd->first_file_type = 2;
    }
}

int	count_pipes(t_token *token)
{
	int	count;

	count = 0;
	while (token)
	{
		if (token->type == PIPE)
			count++;
		token = token->next;
	}
	return (count);
}

void	add_cmd(t_cmd **cmd)
{
	t_cmd	*new_cmd;
	t_cmd	*cur;

	cur = *cmd;
	new_cmd = ft_calloc(1, sizeof(t_cmd));
	if (!new_cmd)
		return ;
	// Changement ici pour initialiser a -1 de base
	/*new_cmd->infile.fd = -1;
	new_cmd->outfile.fd = -1;*/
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

void	define_cmds(t_cmd **cmd, t_token *token)
{
	t_cmd	*cur_cmd;
	t_token	*cur;

	if (!cmd || !token)
		return ;
	init_cmd(cmd, token);
	init_args(cmd, token);
	init_files(cmd, token);
	cur = token;
	cur_cmd = *cmd;
	while (cur)
	{
		if (cur->type == PIPE)
			cur_cmd = cur_cmd->next;
		else if (cur->type == FILE_IN_NAME || cur->type == FILE_OUT_NAME
			|| cur->type == FILE_APPEND_NAME || cur->type == HEREDOC_DELIM)
		{	
			add_files_in_out(cur, cur_cmd);
			check_first_file_type(cur->type, cur_cmd);
		}
		else if (cur->value && cur->type == ARG)
			add_argument(cur_cmd, cur->value);
		cur = cur->next;
	}
}
