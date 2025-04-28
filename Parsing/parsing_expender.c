/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:20:30 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/28 16:46:29 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

static void	skip_quotes(char *str, int *i, int *in_dquote)
{
	if (str[*i] == '"')
	{
		*in_dquote = !*in_dquote;
		(*i)++;
	}
	else if (str[*i] == '\'' && !(*in_dquote))
	{
		(*i)++;
		while (str[*i] && str[*i] != '\'')
			(*i)++;
		if (str[*i])
			(*i)++;
	}
}

void	handle_var(t_token **token, t_prompt *prompt)
{
	t_token	*cur;
	int		i;
	int		in_dquote;

	cur = *token;
	while (cur)
	{
		i = 0;
		in_dquote = 0;
		while (cur->value[i])
		{
			skip_quotes(cur->value, &i, &in_dquote);
			if (cur->value[i] == '$' && cur->value[i + 2]
				&& (cur->value[i + 1] == '\'' || cur->value[i + 1] == '"'
					|| ft_isdigit(cur->value[i + 1])))
				cur->value = replace_by_var(cur->value, &i, prompt);
			if (cur->value[i] == '$' && cur->value[i + 1]
				&& cur->type != HEREDOC_DELIM && (ft_isalnum(cur->value[i + 1])
					|| cur->value[i + 1] == '$' || cur->value[i + 1] == '?'))
				cur->value = replace_by_var(cur->value, &i, prompt);
			else if (cur->value[i])
				i++;
		}
		cur = cur->next;
	}
}

char	*handle_var_heredoc(char *line, t_prompt *prompt)
{
	char	*value;
	int		i;
	int		in_dquote;

	value = line;
	i = 0;
	in_dquote = 0;
	while (value[i])
	{
		skip_quotes(value, &i, &in_dquote);
		if (value[i] == '$' && (value[i + 1] == '\''
				|| value[i + 1] == '"' || ft_isdigit(value[i + 1])))
			value = replace_by_var(value, &i, prompt);
		else if (value[i] == '$' && value[i + 1]
			&& (ft_isalnum(value[i + 1])
				|| value[i + 1] == '$' || value[i + 1] == '?'))
			value = replace_by_var(value, &i, prompt);
		else if (value[i])
			i++;
	}
	return (value);
}
