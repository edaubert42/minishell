/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:10:23 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/27 19:09:48 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	get_path_from_env(t_cmd *cmd, char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			cmd->path_info.raw = env[i] + 5;
			return ;
		}
		i++;
	}
	cmd->path_info.raw = NULL;
}

void	search_path(t_cmd *cmd, char **env)
{
	int	i;

	i = 0;
	if (access(cmd->args[0], X_OK) == 0)
	{
		cmd->final_path = ft_strdup(cmd->args[0]);
		if_not(cmd->final_path, cmd, "Error: malloc final_path failed\n");
		return ;
	}
	get_path_from_env(cmd, env);
	if (!cmd->path_info.raw)
		return ;
	cmd->path_info.paths = ft_split(cmd->path_info.raw, ':');
	while (cmd->path_info.paths[i])
	{
		concat_full_path(cmd, cmd->path_info.paths[i], cmd->args[0]);
		if (access(cmd->path_info.full, X_OK) == 0)
		{
			cmd->final_path = cmd->path_info.full;
			break ;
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
