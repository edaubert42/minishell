/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 13:29:31 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/07 13:07:53 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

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

int	**create_pipes(int count)
{
	int	**pipes;
	int	i;

	pipes = malloc(sizeof(int *) * count);
	if (!pipes)
		return (NULL);
	i = 0;
	while (i < count)
	{
		pipes[i] = malloc(sizeof(int) * 2);
		if (!pipes[i])
			return (NULL);
		if (pipe(pipes[i]) == -1)
			return (NULL);
		i++;
	}
	return (pipes);
}
