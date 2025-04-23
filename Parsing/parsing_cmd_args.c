/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_args.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:34:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/23 19:36:23 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	count_cmds(t_prompt *prompt)
{
	prompt->cmd_count = cmd_len(prompt);
}

void	count_args(t_prompt *prompt)
{
	int		i;
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{
		i = 0;
		while (cur->args && cur->args[i])
			i++;
		cur->arg_count = i;
		cur = cur->next;
	}
}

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
			if (cur_token->type == ARG && *cur_token->value)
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

// void	remove_quotes(t_cmd *cmd)
// {
// 	t_cmd	*cur;
// 	int		i;
// 	char	*tmp;

// 	cur = cmd;
// 	while (cur)
// 	{
// 		i = -1;
// 		while (cur->args[++i])
// 		{
// 			if (cur->args[i] && cur->args[i][0] == '"')
// 			{
// 				tmp = cur->args[i];
// 				cur->args[i] = ft_strtrim(cur->args[i], "\"");
// 				free(tmp);
// 			}
// 			else if (cur->args[i] && cur->args[i][0] == '\'')
// 			{
// 				tmp = cur->args[i];
// 				cur->args[i] = ft_strtrim(cur->args[i], "\'");
// 				free(tmp);
// 			}
// 		}
// 		cur = cur->next;
// 	}
// }