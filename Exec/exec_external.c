/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/24 18:39:44 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void exec_external(t_cmd *cmd, t_prompt *prompt)
{
	pid_t pid;

	pid = fork();
	if_not_int(pid != -1, cmd, "Error: fork");

	if (pid == 0)
	{
		// Fils → gère redirections
		if (cmd->infile.name)
			open_infile(&cmd->infile);
		if (cmd->outfile.name)
			open_outfile(&cmd->outfile);

		if (cmd->infile.fd != -1)
			dup2(cmd->infile.fd, STDIN_FILENO);
		if (cmd->outfile.fd != -1)
			dup2(cmd->outfile.fd, STDOUT_FILENO);

		execve(cmd->final_path, cmd->args, prompt->env);
		prompt->exit_code = 127;
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(cmd->args[0], STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		exit_error(cmd, "Error: execve failed\n");
	}
	else
	{
		// Parent → attend l’enfant
		int status;
		waitpid(pid, &status, 0);
	}
}
