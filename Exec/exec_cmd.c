/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/28 12:27:46 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	child_exec(t_cmd *cmd, t_prompt *prompt, int in_fd, int out_fd, int pipe_fd[2])
{
	int	k;

	if (cmd->infile.fd != -1)
		in_fd = cmd->infile.fd;
	if (cmd->outfile.fd != -1)
		out_fd = cmd->outfile.fd;
	if (in_fd >= 0 && in_fd != STDIN_FILENO)
	{
		if (dup2(in_fd, STDIN_FILENO) == -1)
			exit_error(cmd, "Error: dup2 in_fd failed\n");
		if (close(in_fd) == -1)
			exit_error(cmd, "Error: close in_fd\n");
	}
	if (out_fd >= 0 && out_fd != STDOUT_FILENO)
	{
		if (dup2(out_fd, STDOUT_FILENO) == -1)
			exit_error(cmd, "Error: dup2 out_fd failed\n");
		if (close(out_fd) == -1)
			exit_error(cmd, "Error: close out_fd\n");
	}
	if (pipe_fd)
	{
		if (pipe_fd[0] >= 0)
			close(pipe_fd[0]);
		if (pipe_fd[1] >= 0)
			close(pipe_fd[1]);
	}
	if (cmd->file_error)
		exit(1);
	if (cmd->args)
	{
		k = 0;
		while (cmd->args[k])
			k++;
		//fflush(stdout);
	}
	if (is_builtin(cmd) && !cmd->file_error)
	{
		dispatch_builtin(prompt, cmd);
		exit(0);
	}
	if (!cmd->final_path)
	{
		ft_putstr_fd("minishell: Command not found\n", 2);
		ft_putendl_fd(cmd->args[0], 2);
		exit(prompt->exit_code = 1);
	}
	execve(cmd->final_path, cmd->args, prompt->env);
	prompt->exit_code = 127;
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd->args[0], STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	exit_error(cmd, "Error: execve failed\n");
}

int	pipe_cmds(t_prompt *prompt)
{
	t_cmd	*current;
	int		**pipes;
	int		i;
	pid_t	pid;
	int		in_fd;
	int		out_fd;

	current = prompt->cmd;
	pipes = prompt->pipes;
	i = 0;
	while (current)
	{
		if (i == 0)
			in_fd = STDIN_FILENO;
		else
			in_fd = pipes[i - 1][0];
		if (i == prompt->cmd_count - 1)
			out_fd = STDOUT_FILENO;
		else
			out_fd = pipes[i][1];
		pid = fork();
		if (pid < 0)
			exit_error(NULL, "Error: fork failed\n");
		if (pid == 0)
		{
			if (current->infile.name && !current->file_error)
			{
				open_infile(&current->infile);
				in_fd = current->infile.fd;
			}
			if (current->outfile.name && !current->file_error)
			{
				open_outfile(&current->outfile, current->append_mode);
				out_fd = current->outfile.fd;
			}
			if (i < prompt->cmd_count - 1)
				child_exec(current, prompt, in_fd, out_fd, pipes[i]);
			else
				child_exec(current, prompt, in_fd, out_fd, NULL);
		}
		if (in_fd != STDIN_FILENO)
		{
			if (close(in_fd) == -1)
				exit_error(NULL, "Error: close in_fd failed\n");
		}
		if (out_fd != STDOUT_FILENO)
		{
			if (close(out_fd) == -1)
				exit_error(NULL, "Error: close out_fd failed\n");
		}
		current = current->next;
		i++;
	}
	close_pipes(pipes, prompt->cmd_count - 1);
	return (clean_wait(prompt->cmd, prompt->cmd_count));
}

int	clean_wait(t_cmd *head, int count)
{
	t_cmd	*cur;
	int		i;
	int		status;
	int		last_status;

	cur = head;
	i = 0;
	last_status = 0;
	while (cur && i < count)
	{
		close_file(&cur->infile);
		close_file(&cur->outfile);
		cur = cur->next;
		i++;
	}
	while (wait(&status) > 0)
		last_status = status;
	return (WEXITSTATUS(last_status));
}

int	cmd_len(t_prompt *prompt)
{
	int		i;
	t_cmd	*cur;

	i = 0;
	cur = prompt->cmd;
	while (cur)
	{
		i++;
		cur = cur->next;
	}
	return (i);
}
