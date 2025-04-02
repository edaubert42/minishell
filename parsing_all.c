/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/02 19:12:05 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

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
	remove_quotes(prompt->cmd);
	free_tokens(token);
}
