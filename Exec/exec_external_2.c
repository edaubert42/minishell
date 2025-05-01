/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:13:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/01 19:52:21 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	prepare_path(t_cmd *cmd, t_prompt *prompt, char **out_path)
{
	char	*name;

	name = NULL;
	if (cmd->args && cmd->args[0])
		name = cmd->args[0];
	if (!cmd->args || !name || name[0] == '\0')
	{
		prompt->cmd->exit_code = 0;
		return (1);
	}
	if (is_explicit_path(name))
		*out_path = name;
	else if (cmd->final_path)
		*out_path = cmd->final_path;
	else
	{
		report_cmd_not_found(name, prompt, cmd);
		return (1);
	}
	return (0);
}

int	validate_access(char *path, t_cmd *cmd, t_prompt *prompt)
{
	if (is_explicit_path(path))
	{
		if (check_explicit_path(path, cmd->args[0], prompt, cmd))
			return (1);
	}
	else
	{
		if (check_directory_in_path(path, cmd->args[0], prompt, cmd))
			return (1);
	}
	return (0);
}

void	spawn_and_wait(t_cmd *cmd, t_prompt *prompt, char *path)
{
	pid_t	pid;
	int		status;

	status = 0;
	if_not_int((pid = fork()) != -1, "fork", prompt, cmd);
	if (pid == 0)
	{
		setup_redirections(cmd);
		cmd->exit_code = execve(path, cmd->args, prompt->env);
		handle_exec_error(cmd->args[0], cmd);
	}
	else
	{
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
			cmd->exit_code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			cmd->exit_code = 128 + WTERMSIG(status);
	}
}

void	exec_external(t_cmd *cmd, t_prompt *prompt)
{
	char	*path;

	if (prepare_path(cmd, prompt, &path))
		return ;
	if (validate_access(path, cmd, prompt))
		return ;
	spawn_and_wait(cmd, prompt, path);
}
