/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:34:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/21 13:08:04 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	ft_strreplace(char **str, char *new_value)
{
	if (*str)
		free(*str);
	*str = ft_strdup(new_value);
}

void	add_argument(t_cmd *cmd, char *arg)
{
	int		count;

	if (!cmd || !arg || !cmd->args)
		return ;
	count = 0;
	while (cmd->args[count])
			count++;
	cmd->args[count] = ft_strdup(arg);
}

void	init_args(t_cmd **cmd, t_token *token)
{
	int		count;
	t_cmd	*cur;
	t_token	*cur_token;

	cur = *cmd;
	cur_token = token;
	while (cur)
	{
		count = 0;
		if (cur_token && cur_token->type == PIPE)
			cur_token = cur_token->next;
		while (cur_token && cur_token->type != PIPE)
		{	
			if (cur_token->type == ARG)
				count++;
			cur_token = cur_token->next;
		}
		if (count)
		{	
			cur->args = ft_calloc((count + 1), sizeof(char *));
			if (!cur->args)
				return ;
		}
		cur = cur->next;
	}
}
