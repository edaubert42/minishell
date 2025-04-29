/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:10:23 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/29 14:25:25 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

static char	*resolve_exec_path(t_cmd *cmd, char **env);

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

static char	*resolve_exec_path(t_cmd *cmd, char **env)
{
	int		i;
	char	**paths;

	if (access(cmd->args[0], X_OK) == 0)
		return (ft_strdup(cmd->args[0]));
	get_path_from_env(cmd, env);
	if (!cmd->path_info.raw)
		return (NULL);
	paths = ft_split(cmd->path_info.raw, ':');
	i = 0;
	while (paths[i])
	{
		concat_full_path(cmd, paths[i], cmd->args[0]);
		if (access(cmd->path_info.full, X_OK) == 0)
		{
			free_tab(paths);
			return (cmd->path_info.full);
		}
		free(cmd->path_info.full);
		cmd->path_info.full = NULL;
		i++;
	}
	free_tab(paths);
	return (NULL);
}

void	search_path(t_cmd *cmd, char **env)
{
	char	*found;

	found = resolve_exec_path(cmd, env);
	if (found)
		cmd->final_path = found;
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
