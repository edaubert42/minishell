/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/23 16:39:43 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*int	main(int argc, char **argv, char **envp)
{
	t_cmd	*cmd;

	(void)argc;
	(void)argv;
	cmd = ft_calloc(1, sizeof(t_cmd));
	if_not(cmd, NULL, "Error: malloc cmd failed\n");
	cmd->cmd_user = ft_strdup("ls -l"); // TEST ls -l   pwd   echo Hello   whoami   ls -a   env   date   /   nonexistentcommand   badcmd   ./unknown   /bin/fake   ''   ""
	if_not(cmd->cmd_user, cmd, "Error: malloc cmd_user failed\n");
	cmd->args = ft_split(cmd->cmd_user, ' ');
	if_not(cmd->args, cmd, "Error: split cmd_user failed\n");
	if (!cmd->args[0] || cmd->args[0][0] == '\0')
		exit_error(cmd, "Error: empty command\n");
	cmd->envp = envp;
	search_path(cmd);
	if_not(cmd->final_path, cmd, "Error: command not found\n");
	execve(cmd->final_path, cmd->args, cmd->envp);
	perror("execve");
	free_cmd(cmd);
	free(cmd);
	return (1);
}*/

#include "exec.h"

int main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	t_cmd *c1 = init_cmd("cat", envp);
	c1->infile.name = ft_strdup("Makefile");
	c1->outfile.name = NULL;
	t_cmd *c2 = init_cmd("wc -l", envp);
	c2->infile.name = NULL;
	c2->outfile.name = ft_strdup("file2.txt");
	pipe_cmds(c1, c2);
	free_cmd(c1);
	free(c1);
	free_cmd(c2);
	free(c2);
	return (0);
}
