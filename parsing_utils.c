/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:27:28 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/26 17:29:43 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

char	**free_tab(char **tab)
{
	int	i;
	int	len;

	if (!tab)
		return (NULL);
	len = 0;
	i = 0;
	while (tab[len])
		len++;
	while (i < len)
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
