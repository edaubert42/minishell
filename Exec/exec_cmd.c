/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/01 19:51:26 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	error_msg_cmd(t_cmd *cmd, t_prompt *prompt)
{
	cmd->exit_code = 127;
	prompt->exit_code = 127;
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd->args[0], STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	exit_error(cmd, "Error: execve failed\n");
}

void	redir_child_exec(t_cmd *cmd, int *pipe_fd)
{
	if (cmd->infile.fd >= 0 && cmd->infile.fd != STDIN_FILENO)
	{
		if (dup2(cmd->infile.fd, STDIN_FILENO) == -1)
			exit_error(cmd, "Error: dup2 in_fd failed\n");
		if (close(cmd->infile.fd) == -1)
			exit_error(cmd, "Error: close in_fd\n");
	}
	if (cmd->outfile.fd >= 0 && cmd->outfile.fd != STDOUT_FILENO)
	{
		if (dup2(cmd->outfile.fd, STDOUT_FILENO) == -1)
			exit_error(cmd, "Error: dup2 out_fd failed\n");
		if (close(cmd->outfile.fd) == -1)
			exit_error(cmd, "Error: close out_fd\n");
	}
	if (pipe_fd)
	{
		if (pipe_fd[0] >= 0)
			close(pipe_fd[0]);
		if (pipe_fd[1] >= 0)
			close(pipe_fd[1]);
	}
}

void	child_exec(t_cmd *cmd, t_prompt *prompt, int pipe_fd[2])
{
	int	k;

	redir_child_exec(cmd, pipe_fd);
	close_pipes(prompt->pipes, prompt->cmd_count - 1);
	if (cmd->file_error)
		exit(1);
	if (cmd->args)
	{
		k = 0;
		while (cmd->args[k])
			k++;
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
		exit(cmd->exit_code = 1);
	}
	execve(cmd->final_path, cmd->args, prompt->env);
	error_msg_cmd(cmd, prompt);
}

int	clean_wait(t_cmd *head, int count)
{
	t_cmd	*cur;
	int		i;
	int		status;
	int		last_status;

	status = 0;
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
	cur = head;
	while (cur->next)
		cur = cur->next;
	cur->exit_code = WEXITSTATUS(last_status);
	return (cur->exit_code);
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
