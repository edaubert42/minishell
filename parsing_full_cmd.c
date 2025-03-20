/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_full_cmd.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:34:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/20 19:58:44 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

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

void	ft_strreplace(char **str, char *new_value)
{
	if (*str)
		free(*str);
	*str = ft_strdup(new_value);
}

void	add_redir_in_out(t_token *cur, t_cmd *cur_cmd)
{
	if (cur->type == FILE_IN_NAME)
		ft_strreplace(&cur_cmd->input_file, cur->value);
	else if (cur->type == FILE_OUT_NAME)
	{
		ft_strreplace(&cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 0;
	}
	else if (cur->type == FILE_APPEND_NAME)
	{
		ft_strreplace(&cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 1;
	}
	else if (cur->type == HEREDOC_DELIM)
		ft_strreplace(&cur_cmd->heredoc_delim, cur->value);
}

void	add_cmd(t_cmd **cmd)
{
	t_cmd	*new_cmd;
	t_cmd	*cur;

	cur = *cmd;
	new_cmd = malloc(sizeof(t_cmd));
	if (!new_cmd)
		return ;
	new_cmd->args = NULL;
	new_cmd->input_file = NULL;
	new_cmd->output_file = NULL;
	new_cmd->append_mode = 0;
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

void	add_argument(t_cmd *cmd, char *arg)
{
	int		count;
	
	if (!cmd || !arg || !cmd->args)
		return ;
	count = 0;
	while (cmd->args[count])
			count++;
	cmd->args[count] = ft_strdup(arg);
}

void	init_args(t_cmd **cmd, t_token *token)
{
	int		count;
	t_cmd	*cur;
	t_token	*cur_token;
	
	cur = *cmd;
	cur_token = token;
	while (cur)
	{
		count = 0;
		if (cur_token && cur_token->type == PIPE)
			cur_token = cur_token->next;
		while(cur_token && cur_token->type != PIPE)
		{	
			if (cur_token->type == ARG)
				count++;
			cur_token = cur_token->next;
		}
		if (count)
		{	
			cur->args = ft_calloc((count + 1), sizeof(char *));
			if (!cur->args)
				return ;
		}
		cur = cur->next;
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
	cur = token;
	cur_cmd = *cmd;
	while (cur)
	{
		if (cur->type == PIPE)
			cur_cmd = cur_cmd->next;
		else if (cur->type == FILE_IN_NAME || cur->type == FILE_OUT_NAME
				|| cur->type == FILE_APPEND_NAME || cur->type == HEREDOC_DELIM)
			add_redir_in_out(cur, cur_cmd);
		else if (cur->value && cur->type == ARG)
			add_argument(cur_cmd, cur->value);
		cur = cur->next;
	}
}
