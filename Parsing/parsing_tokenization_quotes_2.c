/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_quotes_2.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 21:29:30 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 21:30:57 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	find_nb_quotes(char *str)
{
	int	count;
	int	i;
	int	quote;

	quote = 0;
	count = 0;
	i = -1;
	while (str[++i])
	{
		if (!quote && (str[i] == '"' || str[i] == '\''))
		{
			quote = str[i];
			count++;
		}
		else if (quote && str[i] == quote)
			quote = !str[i];
	}
	return (count * 2);
}

char	*dup_without_quotes(char *to_dup)
{
	int		i;
	int		j;
	char	*new_str;
	int		quote;

	if (!to_dup)
		return (NULL);
	new_str = malloc(ft_strlen(to_dup) + 1);
	if (!new_str)
		return (NULL);
	i = 0;
	j = 0;
	quote = 0;
	while (to_dup[i])
	{
		if (!quote && (to_dup[i] == '"' || to_dup[i] == '\''))
			quote = to_dup[i++];
		else if (quote && to_dup[i] == quote)
			quote = !to_dup[i++];
		else
			new_str[j++] = to_dup[i++];
	}
	new_str[j] = '\0';
	return (new_str);
}

void	remove_quotes_token(t_token **token)
{
	char	*new_arg;
	t_token	*cur_token;

	if (!token || !*token)
		return ;
	new_arg = NULL;
	cur_token = *token;
	while (cur_token)
	{
		if (ft_strchr(cur_token->value, '\'')
			|| ft_strchr(cur_token->value, '"'))
		{
			new_arg = dup_without_quotes(cur_token->value);
			if (new_arg)
			{
				free(cur_token->value);
				cur_token->value = new_arg;
			}
		}
		cur_token = cur_token->next;
	}
}

void	remove_quotes(t_prompt *prompt)
{
	int		i;
	char	*new_arg;
	t_cmd	*cur_cmd;

	if (!prompt || !prompt->cmd)
		return ;
	cur_cmd = prompt->cmd;
	while (cur_cmd)
	{
		i = -1;
		while (cur_cmd->args && cur_cmd->args[++i])
		{
			if (ft_strchr(cur_cmd->args[i], '\'')
				|| ft_strchr(cur_cmd->args[i], '"'))
			{
				new_arg = dup_without_quotes(cur_cmd->args[i]);
				if (new_arg)
				{
					free(cur_cmd->args[i]);
					cur_cmd->args[i] = new_arg;
				}
			}
		}
		cur_cmd = cur_cmd->next;
	}
}
