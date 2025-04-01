/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 13:29:31 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/03/31 17:23:47 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_pipes(int **pipes, int count)
{
	int	i = 0;
	while (i < count)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

void	free_pipes(int **pipes, int count)
{
	int	i = 0;

	while (i < count)
	{
		free(pipes[i]);
		i++;
	}
	free(pipes);
}

void	free_exec(t_exec *exec)
{
	int	i = 0;

	while (i < exec->cmd_count - 1)
		free(exec->pipes[i++]);
	free(exec->pipes);

	i = 0;
	while (i < exec->cmd_count)
	{
		free_cmd(exec->cmds[i]);
		free(exec->cmds[i]);
		i++;
	}
	free(exec->cmds);

	free(exec);
}
