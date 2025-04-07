/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 10:02:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 16:53:43 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Libère un tableau de chaînes (char **)
void	free_tab(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return;
	while (tab[i])
	{
		free(tab[i]);
		tab[i] = NULL;
		i++;
	}
	free(tab);
}

// Libère proprement une structure t_cmd
// - Libère chaque champ alloué dynamiquement (cmd_user, args, final_path...)
// - Vérifie que final_path et path_info.full ne pointent pas sur la même adresse avant double free
void	free_cmd(t_cmd *cmd)
{
	// if (cmd->cmd_user)
	// 	free(cmd->cmd_user);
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

void	free_all_cmds(t_cmd **cmds)
{
	int i;
	
	i = 0;
	while (cmds[i])
	{
		free_cmd(cmds[i]);
		free(cmds[i]);
		i++;
	}
	free(cmds);
}
