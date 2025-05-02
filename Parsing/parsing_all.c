/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/02 10:59:57 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	init_tokens(t_token **token, t_prompt *prompt)
{
	parse_spaces_quotes(prompt->input, token);
	parse_special_char(token);
	token_type_operator(*token);
	token_type_args_files(*token);
	handle_var(token, prompt);
	remove_quotes_token(token);
}

int	parse_input(t_prompt *prompt)
{
	t_token	*token;

	token = NULL;
	if (prompt->cmd)
	{	
		free_cmds(prompt->cmd);
		prompt->cmd = NULL;
	}
	init_tokens(&token, prompt);
	if (parse_error(token, prompt) == -1)
		return (free(prompt->input), free_tokens(token), 1);
	define_cmds(prompt, token);
	count_cmds(prompt);
	count_args(prompt);
	define_infile_outfile(prompt);
	open_files(prompt, token);
	free_tokens(token);
	if (prompt->heredoc_interrupted)
	{
		try_free(prompt->input);
		prompt->input = NULL;
		prompt->heredoc_interrupted = 0;
		return (1);//rl_on_new_line(), rl_replace_line("", 0), 1);
	}
	return (0);
}
