/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_operators.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 11:03:50 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/27 20:16:41 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	is_inside_quotes(char *value, int pos)
{
	int	quote;
	int	i;

	quote = 0;
	i = 0;
	while (i < pos)
	{
		if (value[i] == '\'' || value[i] == '"')
			quote = value[i];
		else if (value[i] == quote)
			quote = 0;
		i++;
	}
	return (quote);
}

int	find_new_tokens(t_token *token)
{
	int	i;
	int	count;

	count = 1;
	i = 0;
	while (token->value[i])
	{
		if ((token->value[i] == '<' || token->value[i] == '>' || token->value[i] == '|') && !is_inside_quotes(token->value, i))
		{
			count++;
			if ((token->value[i] == '<' && token->value[i + 1] == '<')
				|| (token->value[i] == '>' && token->value[i + 1] == '>'))
				i++;
		}
		i++;
	}
	return (count);
}

t_token	*split_tokens(t_token *token)
{
	t_token	*new_tokens = NULL;
	int		i = 0;
	int		start = 0;
	int		no_expand_next = 0;

	while (token->value[i])
	{
		if ((token->value[i] == '<' || token->value[i] == '>' || token->value[i] == '|')
			&& !is_inside_quotes(token->value, i))
		{
			add_substr_token(&new_tokens, token->value, start, i, 0);
			if (token->value[i] == '<' && token->value[i + 1] == '<')
				no_expand_next = 1;
			else
				no_expand_next = 0;

			add_special_char(&new_tokens, token->value, &i);
			start = i;
		}
		else
			i++;
	}
	add_substr_token(&new_tokens, token->value, start, i, no_expand_next);
	return (new_tokens);
}

void	insert_new_tokens(t_token *token, t_token *new_tokens)
{
	t_token	*old_next;
	t_token	*last_new;

	old_next = token->next;
	free(token->value);
	token->value = new_tokens->value;
	last_new = new_tokens;
	while (last_new->next)
		last_new = last_new->next;
	last_new->next = old_next;
	token->next = new_tokens->next;
	free(new_tokens);
}

void	parse_special_char(t_token **tokens)
{
	int		nb_tokens;
	t_token	*current;
	t_token	*tmp_new_tokens;

	current = *tokens;
	while (current)
	{
		nb_tokens = find_new_tokens(current);
		if (nb_tokens > 1)
		{
			tmp_new_tokens = split_tokens(current);
			insert_new_tokens(current, tmp_new_tokens);
		}
		current = current->next;
	}
}
