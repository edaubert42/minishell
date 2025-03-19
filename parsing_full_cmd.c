/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_full_cmd.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:34:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/19 19:53:36 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

t_cmd	*define_cmd(t_token *token)
{
	t_cmd	*cmd;
	t_cmd	*cur_cmd;
	t_token	*cur;

	cmd = NULL;
	cur = token;
	cmd = init_cmd(cmd);
	cur_cmd = cmd;
	while (cur)
	{
		if (cur->type == PIPE)

	}
}