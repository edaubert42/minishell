/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_cmds.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:46:57 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/29 18:07:25 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	compute_fds(t_cmd *current, t_prompt *prompt, int index)
{
	if (index == 0)
		current->infile.fd = STDIN_FILENO;
	else
		current->infile.fd = prompt->pipes[index - 1][0];
	if (index == prompt->cmd_count - 1)
		current->outfile.fd = STDOUT_FILENO;
	else
		current->outfile.fd = prompt->pipes[index][1];
}

void	process_child(t_cmd *current, t_prompt *prompt, int *pipe_fd)
{
	if (current->infile.name && !current->file_error)
		open_infile(&current->infile);
	if (current->outfile.name && !current->file_error)
		open_outfile(&current->outfile, current->append_mode);
	child_exec(current, prompt, current->infile.fd,
		current->outfile.fd, pipe_fd);
}

void	cleanup_fds(t_cmd *current)
{
	if (current->infile.fd != STDIN_FILENO
		&& close(current->infile.fd) == -1)
		exit_error(NULL, "Error: close in_fd failed\n");
	if (current->outfile.fd != STDOUT_FILENO
		&& close(current->outfile.fd) == -1)
		exit_error(NULL, "Error: close out_fd failed\n");
}

void	handle_command(t_prompt *prompt, t_cmd *current, int index)
{
	pid_t	pid;

	compute_fds(current, prompt, index);
	pid = fork();
	if (pid < 0)
		exit_error(NULL, "Error: fork failed\n");
	if (pid == 0)
	{
		if (index < prompt->cmd_count - 1)
			process_child(current, prompt, prompt->pipes[index]);
		else
			process_child(current, prompt, NULL);
	}
	else
	{
		cleanup_fds(current);
	}
}

int	pipe_cmds(t_prompt *prompt)
{
	t_cmd	*current;
	int		i;

	current = prompt->cmd;
	i = 0;
	while (current)
	{
		handle_command(prompt, current, i);
		current = current->next;
		i++;
	}
	close_pipes(prompt->pipes, prompt->cmd_count - 1);
	return (clean_wait(prompt->cmd, prompt->cmd_count));
}
