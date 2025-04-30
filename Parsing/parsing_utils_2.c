/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:36:01 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/30 19:09:52 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	skip_to_next_pipe_token(t_token **token)
{
	while ((*token) && (*token)->type != PIPE)
		(*token) = (*token)->next;
}

int	has_spaces(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\t' || str[i] == ' ')
			return (1);
		i++;
	}
	return (0);
}

void	check_first_file_type(int type, t_cmd *cmd)
{
	if (!cmd->first_file_type)
	{
		if (type == FILE_IN_NAME)
			cmd->first_file_type = 1;
		else if (type == FILE_OUT_NAME || type == FILE_APPEND_NAME)
			cmd->first_file_type = 2;
	}
}

int	count_pipes(t_token *token)
{
	int	count;

	count = 0;
	while (token)
	{
		if (token->type == PIPE)
			count++;
		token = token->next;
	}
	return (count);
}

int	is_not_file(int type)
{
	if (type == FILE_IN_NAME)
		return (0);
	if (type == FILE_OUT_NAME)
		return (0);
	if (type == FILE_APPEND_NAME)
		return (0);
	if (type == HEREDOC_DELIM)
		return (0);
	return (1);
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
		printf("infile effectif : %s\n", cur->infile.name);
		printf("outfile effectif : %s\n", cur->outfile.name);
		printf("Append mode : %d\n\n", cur->append_mode);
		printf("exit code : %d\n", cur->exit_code);
		printf("executed : %d\n", cur->executed);
		cur = cur->next;
	}
}
*/