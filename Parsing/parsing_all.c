/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/10 12:20:11 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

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
	// print_list(token);
	if (parse_error(token) == -1)
		return (free_tokens(token));
	define_cmds(&prompt->cmd, token);
	count_cmds(prompt);
	count_args(prompt);
	define_infile_outfile(prompt);
	open_files(prompt);
	free_tokens(token);
}
