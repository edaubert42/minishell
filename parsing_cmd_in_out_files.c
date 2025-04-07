/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_in_out_files.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 11:37:06 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/21 15:08:04 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/04/01 14:31:33 by edaubert         ###   ########.fr       */
>>>>>>> Edouard
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

void	add_file_names(char **files, char *file)
{
	int	i;

	if (!files)
		return ;
	i = 0;
	while (files[i])
		i++;
	files[i] = ft_strdup(file);
}

int	count_files(t_token *token, int type)
{
	int		infiles;
	int		outfiles;
	t_token	*cur;

	infiles = 0;
	outfiles = 0;
	cur = token;
	while (cur)
	{
		if (cur->type == PIPE)
			break ;
		if (cur->type == FILE_IN_NAME)
			infiles++;
		if (cur->type == FILE_OUT_NAME || cur->type == FILE_APPEND_NAME)
			outfiles++;
		cur = cur->next;
	}
	if (type == FILE_IN_NAME)
		return (infiles);
	else
		return (outfiles);
}

void	add_files_in_out(t_token *cur, t_cmd *cur_cmd)
{
	if (cur->type == FILE_IN_NAME)
		add_file_names(cur_cmd->input_file, cur->value);
	else if (cur->type == FILE_OUT_NAME)
	{
		add_file_names(cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 0;
	}
	else if (cur->type == FILE_APPEND_NAME)
	{
		add_file_names(cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 1;
	}
	else if (cur->type == HEREDOC_DELIM)
		ft_strreplace(&cur_cmd->heredoc_delim, cur->value);
}

void	init_files(t_cmd **cmd, t_token *token)
{
	int		infiles;
	int		outfiles;
	t_cmd	*cur;
	t_token	*cur_token;

	cur = *cmd;
	cur_token = token;
	while (cur && cur_token)
	{
		infiles = 0;
		outfiles = 0;
		if (cur_token && cur_token->type == PIPE)
			cur_token = cur_token->next;
		infiles = count_files(cur_token, FILE_IN_NAME);
		outfiles = count_files(cur_token, FILE_OUT_NAME);
		if (infiles)
			cur->input_file = ft_calloc(infiles + 1, sizeof(char *));
		if (outfiles)
			cur->output_file = ft_calloc(outfiles + 1, sizeof(char *));
		while (cur_token && cur_token->type != PIPE)
			cur_token = cur_token->next;
		cur = cur->next;
	}
}
