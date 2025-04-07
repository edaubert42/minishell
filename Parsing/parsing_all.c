/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 17:41:07 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	count_cmds(t_prompt *prompt)
{
	prompt->cmd_count = cmd_len(prompt);
}

void	count_args(t_prompt *prompt)
{
	int		i;
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{
		i = 0;
		while (cur->args[i])
			i++;
		cur->arg_count = i;
		cur = cur->next;
	}
}

void	define_infile_outfile(t_prompt *prompt)
{
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{
		if (cur->input_file && cur->input_file[0])
			cur->infile.name = last_string(cur->input_file);
		if (cur->output_file && cur->output_file[0])
			cur->outfile.name = last_string(cur->input_file);
		cur = cur->next;
	}
}

void	parse_input(t_prompt *prompt)
{
	t_token	*token;

	token = NULL;
	if (prompt->cmd)
	{
		free_cmds(prompt->cmd);
		prompt->cmd = NULL;
	}
	parse_spaces_quotes(prompt->input, &token);
	parse_special_char(&token);
	handle_var(&token, prompt);
	token_type_operator(token);
	token_type_args_files(token);
	define_cmds(&prompt->cmd, token);
	count_cmds(prompt);
	count_args(prompt);
	define_infile_outfile(prompt);
	remove_quotes(prompt->cmd);
	free_tokens(token);
}
