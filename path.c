/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:10:23 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:44:33 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/exec.h"

void	get_path_from_env(t_cmd *cmd)
{
	int	i;
	
	i = 0;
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
		if_not(cmd->final_path, cmd, "Error: malloc final_path failed\n");
		return;
	}
	get_path_from_env(cmd);
	if_not(cmd->path_info.raw, cmd, "Error: PATH not found\n");

	cmd->path_info.paths = ft_split(cmd->path_info.raw, ':');
	if_not(cmd->path_info.paths, cmd, "Error: split PATH failed\n");

	while (cmd->path_info.paths[i])
	{
		concat_full_path(cmd, cmd->path_info.paths[i], cmd->args[0]);
		if (access(cmd->path_info.full, X_OK) == 0)
		{
			cmd->final_path = cmd->path_info.full;
			return;
		}
		free(cmd->path_info.full);
		cmd->path_info.full = NULL;
		i++;
	}
	free_tab(cmd->path_info.paths);
	cmd->path_info.paths = NULL;
}

void	concat_full_path(t_cmd *cmd, char *dir, char *arg)
{
	char	*tmp;

	if (cmd->path_info.full)
	{
		free(cmd->path_info.full);
		cmd->path_info.full = NULL;
	}
	tmp = ft_strjoin(dir, "/");
	if_not(tmp, cmd, "Error: malloc (strjoin 1) failed\n");

	cmd->path_info.full = ft_strjoin(tmp, arg);
	free(tmp);
	if_not(cmd->path_info.full, cmd, "Error: malloc (strjoin 2) failed\n");
}
