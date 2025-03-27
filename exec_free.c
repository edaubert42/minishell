/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 10:02:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/27 11:21:11 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Libère un tableau de chaînes (char **)
// - Libère chaque élément puis le tableau lui-même
// - Met chaque pointeur à NULL après libération
void	free_tab(char **tab)
{
	int	i = 0;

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
// - Ne libère pas path_info.raw car il pointe dans envp (non alloué)
// - Vérifie que final_path et path_info.full ne pointent pas sur la même adresse avant double free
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
