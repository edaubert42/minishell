/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_open_files.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 18:29:59 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/25 16:07:00 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	check_file_name(t_token *tokens, t_prompt *prompt)
{
	t_token	*cur;

	cur = tokens;
	while (cur)
	{
		if (!is_not_file(cur->type) && cur->value[0] == '$')
		{
			ft_putstr_fd("minishell: ", STDERR_FILENO);
			ft_putstr_fd(cur->value, STDERR_FILENO);
			ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
			prompt->exit_code = 1;
			return (-1);
		}
		cur = cur->next;
	}
	return (0);
}

void	file_error(char *file, t_prompt *prompt)
{
	if (access(file, F_OK) == -1)
		ft_putstr_fd("minishell: no such file or directory: ", STDERR_FILENO);
	else
		ft_putstr_fd("minishell: permission denied: ", STDERR_FILENO);
	ft_putstr_fd(file, STDERR_FILENO);
	ft_putchar_fd('\n', STDERR_FILENO);
	prompt->exit_code = 1;
}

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
	int		i;
	int		fd;

	i = 0;
	while (cmd->output_file && ft_strcmp(cmd->output_file[i], file))
		i++;
	if (!ft_strcmp(cmd->output_file[i], file))
	{	
		fd = open_right_mode(cmd->output_file[i], cmd->append_mode);
		if (fd == -1)
		{
			file_error(cmd->output_file[i], prompt);
			cmd->file_error = 2;
			return (1);
		}
		if (fd >= 0 && fd != STDOUT_FILENO)
			close(fd);
		else
		{	
			cmd->infile.name = ft_strdup(cmd->output_file[i]);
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
		fd = open(cmd->input_file[i], O_RDONLY);
		if (fd == -1)
		{
			file_error(cmd->input_file[i], prompt);
			cmd->file_error = 2;
			return (1);
		}
		if (cmd->input_file[i + 1])
			close(fd);
		else
		{	
			cmd->infile.name = ft_strdup(cmd->input_file[i]);
			cmd->infile.fd = fd;
		}
	}
	return (0);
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


// int try_output_files(t_cmd *cmd, t_prompt *prompt)
// {
// 	t_cmd	*cur = cmd;
// 	int		i = 0;
// 	int		fd;

// 	while (cur->output_file && cur->output_file[i])
// 	{
// 		fd = open_right_mode(cur->output_file[i], cur->append_mode);
// 		if (fd == -1)
// 		{
// 			file_error(cur->output_file[i], prompt);
// 			cur->file_error = 2;
// 			return (1);
// 		}
// 		if (cur->output_file[i + 1])
// 		{
// 			if (fd >= 0 && fd != STDOUT_FILENO)
// 				close(fd);
// 		}
// 		else
// 			cur->outfile.fd = fd;

// 		i++;
// 	}
// 	return (0);
// }

// int	try_open_input_files(t_cmd *cmd, t_prompt *prompt)
// {
// 	t_cmd	*cur = cmd;
// 	int		i = 0;
// 	int		fd;

// 	while (cur->input_file && cur->input_file[i])
// 	{
// 		fd = open(cur->input_file[i], O_RDONLY);
// 		if (fd == -1)
// 		{
// 			file_error(cur->input_file[i], prompt);
// 			cur->file_error = 2;
// 			return (1);
// 		}

// 		// Fermer le précédent si ce n’est pas le dernier
// 		if (cur->input_file[i + 1])
// 			close(fd);
// 		else
// 			cur->infile.fd = fd;

// 		i++;
// 	}
// 	return (0);
// }

// void	open_files(t_prompt *prompt)
// {
// 	t_cmd	*cur;

// 	cur = prompt->cmd;
// 	while (cur)
// 	{
// 		if (cur->first_file_type == 1)
// 			try_open_input_files(cur, prompt);
// 		else if (cur->first_file_type == 2)
// 			try_output_files(cur, prompt);
// 		cur = cur->next;
// 	}
// }