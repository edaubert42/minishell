/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 13:53:54 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	count_cmds(t_prompt *prompt)
{
	prompt->cmd_count = cmd_len(prompt->cmd);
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
	printf("Count : %d\n", prompt->cmd_count);
	remove_quotes(prompt->cmd);
	free_tokens(token);
}
