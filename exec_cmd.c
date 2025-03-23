/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/23 19:52:53 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*init_cmd(char *input, char **envp)
{
	t_cmd *cmd = ft_calloc(1, sizeof(t_cmd));
	if_not(cmd, NULL, "Error: malloc cmd");

	cmd->cmd_user = ft_strdup(input);
	if_not(cmd->cmd_user, cmd, "Error: strdup");

	cmd->args = ft_split(cmd->cmd_user, ' ');
	if_not(cmd->args, cmd, "Error: split");

	cmd->envp = envp;

	if (!cmd->args[0] || cmd->args[0][0] == '\0')
		exit_error(cmd, "Empty command");

	search_path(cmd);
	if_not(cmd->final_path, cmd, "Command not found");

	cmd->infile.name = NULL;
	cmd->infile.fd = -1;
	cmd->outfile.name = NULL;
	cmd->outfile.fd = -1;

	return cmd;
}

void	child_exec(t_cmd *cmd, int in_fd, int out_fd)
{
	if (cmd->infile.fd != -1)
		if_not_int(dup2(cmd->infile.fd, STDIN_FILENO) != -1, cmd, "Error: dup2 in");
	if (cmd->outfile.fd != -1)
		if_not_int(dup2(cmd->outfile.fd, STDOUT_FILENO) != -1, cmd, "Error: dup2 out");
	if (in_fd != STDIN_FILENO)
		if_not_int(close(in_fd), cmd, "Error: close in_fd");
	if (out_fd != STDOUT_FILENO)
		if_not_int(close(out_fd), cmd, "Error: close out_fd");
	execve(cmd->final_path, cmd->args, cmd->envp);
	perror("execve");
	exit_error(cmd, "Error: execve failed");
}

void	pipe_cmds(t_cmd *cmd1, t_cmd *cmd2)
{
	int		fd[2];
	pid_t	pid1, pid2;

	if_not_int(pipe(fd) != -1, NULL, "Error: pipe failed");
	if_not_int(cmd1->infile.name != NULL, cmd1, "No input file for cmd1");
	if (cmd1->infile.name)
		open_infile(&cmd1->infile);
	if (cmd2->outfile.name)
		open_outfile(&cmd2->outfile);
	pid1 = fork();
	if_not_int(pid1 != -1, NULL, "Error: fork 1 failed");
	if (pid1 == 0)
		child_exec(cmd1, STDIN_FILENO, fd[1]);
	pid2 = fork();
	if_not_int(pid2 != -1, NULL, "Error: fork 2 failed");
	if (pid2 == 0)
		child_exec(cmd2, fd[0], STDOUT_FILENO);
	clean_wait(cmd1);
	clean_wait(cmd2);
	close(fd[0]);
	close(fd[1]);
}

int	clean_wait(t_cmd *cmd)
{
	close(e->file1);
	close(e->file2);
	close(e->pipe_fd[0]);
	close(e->pipe_fd[1]);
	while (waitpid(-1, &e->status, 0) > 0)
	{
	}
	return (WEXITSTATUS(e->status));
}
