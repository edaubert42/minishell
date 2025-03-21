/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:10:23 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 11:23:22 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	get_path_from_env(t_cmd *cmd)
{
	int	i = 0;

	while (cmd->envp[i])
	{
		if (ft_strncmp(cmd->envp[i], "PATH=", 5) == 0)
		{
			cmd->path_info.raw = cmd->envp[i] + 5;
			return;
		}
		i++;
	}
	cmd->path_info.raw = NULL;
}

void	search_path(t_cmd *cmd)
{
	int	i = 0;

	if (access(cmd->args[0], X_OK) == 0)
	{
		cmd->final_path = ft_strdup(cmd->args[0]);
		if_not(cmd->final_path, cmd, "Erreur malloc final_path\n");
		return;
	}
	get_path_from_env(cmd);
	if_not(cmd->path_info.raw, cmd, "Erreur : PATH introuvable\n");
	cmd->path_info.paths = ft_split(cmd->path_info.raw, ':');
	if_not(cmd->path_info.paths, cmd, "Erreur : split PATH\n");
	while (cmd->path_info.paths[i])
	{
		concat_full_path(cmd, cmd->path_info.paths[i], cmd->args[0]);
		if (access(cmd->path_info.full, X_OK) == 0)
		{
			cmd->final_path = cmd->path_info.full;
			free_tab(cmd->path_info.paths);
			return;
		}
		free(cmd->path_info.full);
		i++;
	}
	free_tab(cmd->path_info.paths);
}

void	concat_full_path(t_cmd *cmd, char *dir, char *arg)
{
	char	*tmp;

	tmp = ft_strjoin(dir, "/");
	if_not(tmp, cmd, "Erreur malloc (strjoin 1)\n");
	cmd->path_info.full = ft_strjoin(tmp, arg);
	free(tmp);
	if_not(cmd->path_info.full, cmd, "Erreur malloc (strjoin 2)\n");
}
