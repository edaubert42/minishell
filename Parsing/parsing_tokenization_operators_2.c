/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_operators_2.c                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 15:20:41 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/30 19:59:35 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	ft_swap(char *tmp, char **to_print, int *i)
{
	tmp = to_print[*i];
	to_print[*i] = to_print[*i + 1];
	to_print[*i + 1] = tmp;
	*i = 0;
}

void	add_special_char(t_token **token, char *value, int *i)
{
	char	spec_char;
	char	*new_value;

	spec_char = value[*i];
	if (value[*i + 1] == spec_char
		&& (spec_char == '<' || spec_char == '>'))
	{
		new_value = ft_chardup(spec_char, 2);
		*i += 2;
	}
	else
	{
		new_value = ft_chardup(spec_char, 1);
		(*i)++;
	}
	add_token(token, new_value);
}

void	add_substr_token(t_token **tokens, char *str, int start, int end)
{
	char	*value;

	if (end > start)
	{
		value = ft_substr(str, start, end - start);
		add_token(tokens, value);
	}
}

void	token_type_operator(t_token *tokens)
{
	while (tokens)
	{
		if (!ft_strncmp(tokens->value, "<<", 3))
			tokens->type = REDIR_HEREDOC;
		else if (!ft_strncmp(tokens->value, ">>", 3))
			tokens->type = REDIR_APPEND;
		else if (!ft_strncmp(tokens->value, "<", 2))
			tokens->type = REDIR_IN;
		else if (!ft_strncmp(tokens->value, ">", 2))
			tokens->type = REDIR_OUT;
		else if (!ft_strncmp(tokens->value, "|", 2))
			tokens->type = PIPE;
		tokens = tokens->next;
	}
}
