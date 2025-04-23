/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:27:28 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/23 15:31:22 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// int	check_unclosed_quotes(t_prompt *prompt)
// {
// 	int	i;
// 	int	single_quote;
// 	int	double_quote;

// 	single_quote = 0;
// 	double_quote = 0;
// 	i = 0;
// 	while (prompt->input[i])
// 	{
// 		if (prompt->input[i] == '"')
// 			double_quote++;
// 		else if (prompt->input[i] == '\'')
// 			single_quote++;
// 		i++;
// 	}
// 	if (single_quote % 2 != 0 || double_quote % 2 != 0)
// 	{
// 		ft_putstr_fd("minishell: syntax error: unclosed quote\n", STDERR_FILENO);
// 		add_history(prompt->input);
// 		prompt->exit_code = 2;
// 		return (-1);
// 	}
// 	return (0);
// }

int	check_unclosed_quotes(t_prompt *prompt)
{
	int	i;
	int	quote;

	quote = 0;
	i = 0;
	while (prompt->input[i])
	{
		if (!quote && (prompt->input[i] == '"' || prompt->input[i] == '\''))
			quote = prompt->input[i];
		while (prompt->input[i] && prompt->input[i] != quote)
			i++;
		if (!prompt->input[i])
			break ;
		if (prompt->input[i] == quote)
			quote = 0;
		i++;
	}
	if (quote)
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", STDERR_FILENO);
		add_history(prompt->input);
		prompt->exit_code = 2;
		return (-1);
	}
	return (0);
}

t_token	*add_token(t_token **head, char *value, int no_expand)
{
	t_token	*new_token;
	t_token	*cur;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->value = value;
	new_token->type = NONE;
	new_token->no_expand = no_expand; // ✅ propagation du flag
	new_token->next = NULL;
	if (*head == NULL)
		*head = new_token;
	else
	{
		cur = *head;
		while (cur->next)
			cur = cur->next;
		cur->next = new_token;
	}
	return (new_token);
}


char	*ft_chardup(char c, int nb)
{
	char	*dup;
	int		i;

	dup = malloc((nb + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < nb)
		dup[i++] = c;
	dup[i] = '\0';
	return (dup);
}

char	*last_string(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		i++;
	if (i > 0)
		return (tab[i - 1]);
	else
		return (NULL);
}
