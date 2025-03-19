/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:27:28 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/18 21:14:23 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	**free_tab(char **tab, int nb)
{
	int	i;

	i = 0;
	while (tab[i] && i < nb)
		free(tab[i++]);
	free(tab);
	tab = NULL;
	return (tab);
}

void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens;
		tokens = tokens->next;
		free(tmp->value);
		free(tmp);
	}
}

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
		printf("[%d %s]	: %s\n", i++, token_type_str[tokens->type], tokens->value);
		tokens = tokens->next;
	}
	printf("\n");
}

void	add_token(t_token **head, char *value)
{
	t_token	*new_token;
	t_token	*cur;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return ;
	new_token->value = value;
	new_token->type = NONE;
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
