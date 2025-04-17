/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 10:02:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/17 22:57:25 by YonathanetS      ###   ########.fr       */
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
	int	i;

	if (!cmd)
		return;

	// Supprimer les fichiers .heredoc_*
	i = 0;
	while (cmd->input_file && cmd->input_file[i])
	{
		if (ft_strnstr(cmd->input_file[i], ".heredoc_", 9))
			unlink(cmd->input_file[i]);
		i++;
	}

	// Libérer le tableau input_file
	if (cmd->input_file)
	{
		free_tab(cmd->input_file);
		cmd->input_file = NULL;
	}

	if (cmd->args)
	{
		free_tab(cmd->args);
		cmd->args = NULL;
	}

	if (cmd->final_path)
	{
		free(cmd->final_path);
		cmd->final_path = NULL;
	}

	if (cmd->path_info.paths)
	{
		free_tab(cmd->path_info.paths);
		cmd->path_info.paths = NULL;
	}

	// path_info.raw : pas de free (pointe dans envp)

	if (cmd->path_info.full && cmd->path_info.full != cmd->final_path)
	{
		free(cmd->path_info.full);
		cmd->path_info.full = NULL;
	}
}




void	free_all_cmds(t_cmd **cmds)
{
	int i = 0;

	if (!cmds)
		return;

	while (cmds[i])
	{
		if (cmds[i]->cmd_free == 0)
		{
			free_cmd(cmds[i]);
			cmds[i]->cmd_free = 1;
		}
		free(cmds[i]);
		cmds[i] = NULL;
		i++;
	}
	free(cmds);
}

