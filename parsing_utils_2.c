/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 12:40:05 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/20 19:42:39 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	free_cmds(t_cmd *cmd)
{
	t_cmd	*tmp;
	
	while (cmd)
	{
		tmp = cmd;
		free_tab(tmp->args);
		free(tmp->input_file);
		free(tmp->output_file);
		free(tmp->heredoc_delim);
		cmd = cmd->next;
		free(tmp);
	}
}