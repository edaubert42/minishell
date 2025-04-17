/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/18 00:10:54 by YonathanetS      ###   ########.fr       */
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

		char buffer[] = "test\n";
		if (write(STDOUT_FILENO, buffer, 5) == -1)
			perror("❌ STDOUT test");

		
		execve(cmd->final_path, cmd->args, prompt->env);
		perror("execve");
		exit_error(cmd, "Error: execve failed\n");
	}
	else
	{
		// Parent → attend l’enfant
		int status;
		waitpid(pid, &status, 0);
	}
}
