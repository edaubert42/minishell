/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 17:45:56 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/15 17:43:28 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int is_builtin(t_cmd *cmd)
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
    if (ft_strcmp(cmd->args[0], "env") == 0) {
        printf("DEBUG: is_builtin returns 1 for env\n");
        return (1);
    }
    if (ft_strcmp(cmd->args[0], "exit") == 0)
        return (1);
    return (0);
}

void	dispatch_builtin(t_prompt *prompt)
{
	if (ft_strcmp(prompt->cmd->args[0], "echo") == 0)
		builtin_echo(prompt->cmd);
	else if (ft_strcmp(prompt->cmd->args[0], "cd") == 0)
		builtin_cd(prompt->cmd, prompt->env);
	else if (ft_strcmp(prompt->cmd->args[0], "pwd") == 0)
		builtin_pwd(prompt->cmd);
	else if (ft_strcmp(prompt->cmd->args[0], "export") == 0)
		builtin_export(prompt->cmd, &prompt->env);
	else if (ft_strcmp(prompt->cmd->args[0], "unset") == 0)
		builtin_unset(prompt->cmd, &prompt->env);
	else if (ft_strcmp(prompt->cmd->args[0], "env") == 0)
		builtin_env(prompt->env);
	else if (ft_strcmp(prompt->cmd->args[0], "exit") == 0)
		builtin_exit(prompt->cmd, prompt);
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
