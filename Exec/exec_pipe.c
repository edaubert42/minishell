/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 13:29:31 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/07 16:45:58 by edaubert         ###   ########.fr       */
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

void	free_exec(t_prompt *prompt)
{
	int	i = 0;

	while (i < prompt->cmd_count - 1)
		free(prompt->pipes[i++]);
	free(prompt->pipes);

	i = 0;
	while (i < prompt->cmd_count)
	{
		free_cmd(&prompt->cmd[i]);
		free(&prompt->cmd[i]);
		i++;
	}
	free(prompt->cmd);

	free(prompt);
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
