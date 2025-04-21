/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_operators.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 11:03:50 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/21 16:39:58 by YonathanetS      ###   ########.fr       */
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
		if ((token->value[i] == '<' || token->value[i] == '>'
				|| token->value[i] == '|')
			&& !is_inside_quotes(token->value, i))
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
			// ⚠️ ICI : token avant l’opérateur → jamais no_expand
			add_substr_token(&new_tokens, token->value, start, i, 0);

			// heredoc ? → le prochain token doit être marqué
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

	// ✅ Token après << reçoit no_expand si flag actif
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

// int	main(int ac, char **av)
// {
// 	int	pos;
// 	int	i;

// 	i = -1;
// 	if (ac <= 1)
// 		return 1;
// 	while (av[++i])
// 		printf("argument %d : %s\n", i, av[i]);
// 	pos = find_pos(av[1]);
// 	printf("OUI (1) ou NON (2) : %d\n", is_inside_quotes(av[1], pos));
// 	printf("Combien de new tokens a creer ? : %d\n", find_new_tokens(av[1]));
// }