/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 17:45:56 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 17:44:12 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	is_builtin(t_cmd *cmd)
{
	if (!cmd || !cmd->args || !cmd->args[0])
		return (0);
	if (ft_strncmp(cmd->args[0], "echo", 4) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "cd", 2) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "pwd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "export", 6) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "unset", 5) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "env", 3) == 0)
		return (1);
	if (ft_strncmp(cmd->args[0], "exit", 4) == 0)
		return (1);
	return (0);
}


void	dispatch_builtin(t_prompt *prompt)
{
	if (ft_strncmp(prompt->cmd->args[0], "echo", 4) == 0)
		builtin_echo(prompt->cmd);
	else if (ft_strncmp(prompt->cmd->args[0], "cd", 2) == 0)
		builtin_cd(prompt->cmd, prompt->env);
	else if (ft_strncmp(prompt->cmd->args[0], "pwd", 3) == 0)
		builtin_pwd(prompt->cmd);
	else if (ft_strncmp(prompt->cmd->args[0], "export", 6) == 0)
		builtin_export(prompt->cmd, &prompt->env);
	else if (ft_strncmp(prompt->cmd->args[0], "unset", 5) == 0)
		builtin_unset(prompt->cmd, &prompt->env);
	else if (ft_strncmp(prompt->cmd->args[0], "env", 3) == 0)
		builtin_env(prompt->env);
	else if (ft_strncmp(prompt->cmd->args[0], "exit", 4) == 0)
		builtin_exit(prompt->cmd, prompt->env);
}

void	exec_builtin(t_prompt *prompt)
{
	t_cmd	*cmd;

	cmd = prompt->cmd;
	if (cmd->infile.name)
		open_infile(&cmd->infile);
	if (cmd->outfile.name)
		open_outfile(&cmd->outfile);

	if (cmd->infile.fd != -1)
		dup2(cmd->infile.fd, STDIN_FILENO);
	if (cmd->outfile.fd != -1)
		dup2(cmd->outfile.fd, STDOUT_FILENO);

	dispatch_builtin(prompt);

	close_file(&cmd->infile);
	close_file(&cmd->outfile);
}
