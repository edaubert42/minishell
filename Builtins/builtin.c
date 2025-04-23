/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 17:45:56 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/23 19:38:38 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	is_builtin(t_cmd *cmd)
{
	if (!cmd || !cmd->args || !cmd->args[0])
		return (0);
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "cd") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "export") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "unset") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "env") == 0)
		return (1);
	if (ft_strcmp(cmd->args[0], "exit") == 0)
		return (1);
	return (0);
}

void	dispatch_builtin(t_prompt *prompt)
{
	if (ft_strcmp(prompt->cmd->args[0], "echo") == 0)
		builtin_echo(prompt->cmd, prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "cd") == 0)
		builtin_cd(prompt->cmd, prompt->env, prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "pwd") == 0)
		builtin_pwd(prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "export") == 0)
		builtin_export(prompt->cmd, &prompt->env, prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "unset") == 0)
		builtin_unset(prompt->cmd, &prompt->env, prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "env") == 0)
		builtin_env(prompt->env, prompt);
	else if (ft_strcmp(prompt->cmd->args[0], "exit") == 0)
		builtin_exit(prompt->cmd, prompt);
}

void	exec_builtin(t_prompt *prompt)
{
	t_cmd	*cmd;
	// int		save_in;
	// int		save_out;

	// save_in = dup(STDIN_FILENO);
	// save_out = dup(STDOUT_FILENO);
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
	// dup2(save_in, STDIN_FILENO);
	// dup2(save_out, STDOUT_FILENO);
	close_file(&cmd->infile);
	close_file(&cmd->outfile);
	
}
