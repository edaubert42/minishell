/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_args.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 17:15:07 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/16 14:59:22 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	is_not_operator(char *value)
{
	if (!ft_strncmp(value, "<", 2))
		return (0);
	if (!ft_strncmp(value, ">", 2))
		return (0);
	if (!ft_strncmp(value, "<<", 3))
		return (0);
	if (!ft_strncmp(value, ">>", 3))
		return (0);
	if (!ft_strncmp(value, "|", 2))
		return (0);
	return (1);
}

void	token_type_args_files(t_token *tokens)
{
	t_token	*cur;
	t_token	*next;

	cur = tokens;
	while (cur)
	{
		next = cur->next;
		if (cur->type == REDIR_IN && next && is_not_operator(next->value))
			next->type = FILE_IN_NAME;
		else if (cur->type == REDIR_OUT && next && is_not_operator(next->value))
			next->type = FILE_OUT_NAME;
		else if (cur->type == REDIR_HEREDOC
			&& next && is_not_operator(next->value))
			next->type = HEREDOC_DELIM;
		else if (cur->type == REDIR_APPEND
			&& next && is_not_operator(next->value))
			next->type = FILE_APPEND_NAME;
		else if (cur->type == NONE && is_not_operator(cur->value))
			cur->type = ARG;
		cur = cur->next;
	}
}
