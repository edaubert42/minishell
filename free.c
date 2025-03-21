/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 10:02:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:05:38 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// void	free_tab(char **tab)
// {
// 	int	i = 0;

// 	if (!tab)
// 		return;
// 	while (tab[i])
// 	{
// 		free(tab[i]);
// 		tab[i] = NULL;
// 		i++;
// 	}
// 	free(tab);
// }

void	free_cmd(t_cmd *cmd)
{
	if (cmd->cmd_user)
		free(cmd->cmd_user);
	if (cmd->args)
		free_tab(cmd->args);
	if (cmd->final_path)
		free(cmd->final_path);
	if (cmd->path_info.paths)
		free_tab(cmd->path_info.paths);
	// pas besoin de free path_info.raw (pointe dans envp)
	if (cmd->path_info.full && cmd->path_info.full != cmd->final_path)
		free(cmd->path_info.full);
}
