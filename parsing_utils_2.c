/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 12:40:05 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/28 14:07:55 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

void	free_cmds(t_cmd *cmd)
{
	t_cmd	*tmp;

	tmp = cmd;
	while (tmp)
	{
		if (tmp->args)
			free_tab(tmp->args);
		if (tmp->input_file)
			free_tab(tmp->input_file);
		if (tmp->output_file)
			free_tab(tmp->output_file);
		if (tmp->heredoc_delim)
			free(tmp->heredoc_delim);
		tmp = tmp->next;
	}
	free(cmd);
}
/*
void	print_list(t_token *tokens)
{
	int	i;
	const char *token_type_str[] = {
		"NONE",
		"ARG",
		"PIPE",
		"FILE_IN",
		"FILE_OUT",
		"HERE_DOC",
		"FILE_OUT_SUR",
		"OPEN_FILE",
		"LIMITOR",
		"EXIT_FILE",
		"EXIT_FILE_RET"
	};

	i = 0;
	while (tokens)
	{
		printf("[%d %s]	: %s\n", i++, \
			token_type_str[tokens->type], tokens->value);
		tokens = tokens->next;
	}
	printf("\n");
}

void	print_cmd(t_cmd *cmd)
{
	int		i;
	int		n;
	t_cmd	*cur;

	i = 0;
	cur = cmd;
	while (cur)
	{
		n = 0;
		printf("full command [%d] : ", i++);
		if (cur->args)
		{
			while (cur->args[n])
				printf("[%s] ", cur->args[n++]);
		}
		else
			printf("NO ARGS\n");
		printf("\n");
		n = 0;
		if (cur->input_file)
		{
			printf("Nom des infiles : ");
			while (cur->input_file[n])
				printf("[%s] ", cur->input_file[n++]);
			printf("\n");
		}
		n = 0;
		if (cur->output_file)
		{
			printf("Nom des outfiles : ");
			while (cur->output_file[n])
				printf("[%s] ", cur->output_file[n++]);
			printf("\n");
		}
		printf("Append mode : %d\n\n", cur->append_mode);
		cur = cur->next;
	}
}
*/
