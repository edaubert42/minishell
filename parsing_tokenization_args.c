/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_args.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 17:15:07 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/21 15:07:56 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/03/26 14:46:27 by edaubert         ###   ########.fr       */
>>>>>>> Edouard
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

int	is_not_operator(char *value)
{
	if (!ft_strncmp(value, "<", 1))
		return (0);
	if (!ft_strncmp(value, ">", 1))
		return (0);
	if (!ft_strncmp(value, "<<", 2))
		return (0);
	if (!ft_strncmp(value, ">>", 2))
		return (0);
	if (!ft_strncmp(value, "|", 1))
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
		if (cur->type == REDIR_IN && next)
			next->type = FILE_IN_NAME;
		else if (cur->type == REDIR_OUT && next)
			next->type = FILE_OUT_NAME;
		else if (cur->type == REDIR_HEREDOC && next)
			next->type = HEREDOC_DELIM;
		else if (cur->type == REDIR_APPEND && next)
			next->type = FILE_APPEND_NAME;
		else if (cur->type == NONE && is_not_operator(cur->value))
			cur->type = ARG;
		cur = cur->next;
	}
}
