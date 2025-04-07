/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:27:28 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/21 16:08:04 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/04/02 19:35:32 by edaubert         ###   ########.fr       */
>>>>>>> Edouard
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

<<<<<<< HEAD
char	**free_tab_parsing(char **tab)
=======
int	check_unclosed_quotes(t_prompt *prompt)
>>>>>>> Edouard
{
	int	i;
	int	single_quote;
	int	double_quote;

	single_quote = 0;
	double_quote = 0;
	i = 0;
	while (prompt->input[i])
	{
		if (prompt->input[i] == '"')
			double_quote++;
		else if (prompt->input[i] == '\'')
			single_quote++;
		i++;
	}
	if (single_quote % 2 != 0 || double_quote % 2 != 0)
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", STDERR_FILENO);
		free(prompt->input);
		return (-1);
	}
	return (0);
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
