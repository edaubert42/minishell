/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_open_files.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 18:29:59 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 18:03:49 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	open_right_mode(char *file, int append_mode)
{
	int	append_flags;
	int	trunc_flags;

	append_flags = O_WRONLY | O_CREAT | O_APPEND;
	trunc_flags = O_WRONLY | O_CREAT | O_TRUNC;
	if (append_mode)
		return (open(file, append_flags, 0644));
	else
		return (open(file, trunc_flags, 0644));
}

int	try_open_output_files(t_cmd *cmd, char *file, t_prompt *prompt)
{
	int	i;
	int	fd;

	i = 0;
	while (cmd->output_file && ft_strcmp(cmd->output_file[i], file))
		i++;
	if (!ft_strcmp(cmd->output_file[i], file))
	{
		if (cmd->outfile.fd > 0 && cmd->outfile.fd != STDOUT_FILENO)
			close(cmd->outfile.fd);
		fd = open_right_mode(cmd->output_file[i], cmd->append_mode);
		if (fd == -1)
		{
			file_error(cmd->output_file[i], prompt);
			cmd->file_error = 2;
			return (cmd->exit_code = 1);
		}
		else
		{
			cmd->outfile.name = cmd->output_file[i];
			cmd->outfile.fd = fd;
		}
	}
	return (0);
}

int	try_open_input_files(t_cmd *cmd, char *file, t_prompt *prompt)
{
	int		i;
	int		fd;

	i = 0;
	while (cmd->input_file && ft_strcmp(cmd->input_file[i], file))
		i++;
	if (!ft_strcmp(cmd->input_file[i], file))
	{
		if (cmd->infile.fd > 0 && cmd->infile.fd != STDIN_FILENO)
			close(cmd->infile.fd);
		fd = open(cmd->input_file[i], O_RDONLY);
		if (fd == -1)
		{
			file_error(cmd->input_file[i], prompt);
			cmd->file_error = 2;
			cmd->executed = -1;
			return (cmd->exit_code = 1);
		}
		else
		{
			cmd->infile.name = cmd->input_file[i];
			cmd->infile.fd = fd;
		}
	}
	return (close(cmd->infile.fd), 0);
}

void	open_files(t_prompt *prompt, t_token *token)
{
	t_cmd	*cur_cmd;
	t_token	*cur_token;

	cur_cmd = prompt->cmd;
	cur_token = token;
	while (cur_cmd)
	{
		while (cur_token && !cur_cmd->file_error)
		{
			if (cur_token->type == PIPE)
			{
				cur_token = cur_token->next;
				break ;
			}
			if (cur_token->type == FILE_IN_NAME)
				try_open_input_files(cur_cmd, cur_token->value, prompt);
			else if (cur_token->type == FILE_OUT_NAME
				|| cur_token->type == FILE_APPEND_NAME)
				try_open_output_files(cur_cmd, cur_token->value, prompt);
			cur_token = cur_token->next;
		}
		if (cur_cmd->file_error)
			skip_to_next_pipe_token(&cur_token);
		cur_cmd = cur_cmd->next;
	}
}
