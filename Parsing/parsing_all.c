/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 19:45:55 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	*dup_without_quotes(char *to_dup)
{
	int i;

	i = 0;
	i++;
	return (to_dup);
}

void	remove_quotes(t_prompt *prompt)
{
	int		i;
	char	*new_arg;
	t_cmd	*cur_cmd;
	
	if (!prompt || !prompt->cmd)
		return ;
	cur_cmd = prompt->cmd;
	while (cur_cmd)
	{
		i = -1;
		while (cur_cmd->args && cur_cmd->args[++i])
		{
			if (ft_strchr(cur_cmd->args[i], '\'') || ft_strchr(cur_cmd->args[i], '"'))
			{
				new_arg = dup_without_quotes(prompt->cmd->args[i]);
				if (new_arg)
				{
					free(cur_cmd->args[i]);
					cur_cmd->args[i] = new_arg;
				}
			}
		}
		cur_cmd = cur_cmd->next;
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
	// print_list(token);
	if (parse_error(token) == -1)
		return (free_tokens(token));
	define_cmds(&prompt->cmd, token);
	remove_quotes(prompt);
	count_cmds(prompt);
	// printf("nombre de commandes : %d\n", prompt->cmd_count);
	count_args(prompt);
	define_infile_outfile(prompt);
	open_files(prompt);
	free_tokens(token);
}
