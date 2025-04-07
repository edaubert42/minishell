/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:44:08 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/exec.h"

// int	main(int argc, char **argv, char **envp)
// {
// 	t_cmd	*cmd;

// 	(void)argc;
// 	(void)argv;
// 	cmd = ft_calloc(1, sizeof(t_cmd));
// 	if_not(cmd, NULL, "Error: malloc cmd failed\n");
// 	cmd->cmd_user = ft_strdup(""""); // TEST ls -l   pwd   echo Hello   whoami   ls -a   env   date   /   nonexistentcommand   badcmd   ./unknown   /bin/fake   ''   ""
// 	if_not(cmd->cmd_user, cmd, "Error: malloc cmd_user failed\n");
// 	cmd->args = ft_split(cmd->cmd_user, ' ');
// 	if_not(cmd->args, cmd, "Error: split cmd_user failed\n");

// 	// ✅ Vérifie si la commande est vide
// 	if (!cmd->args[0] || cmd->args[0][0] == '\0')
// 		exit_error(cmd, "Error: empty command\n");

// 	cmd->envp = envp;
// 	search_path(cmd);
// 	if_not(cmd->final_path, cmd, "Error: command not found\n");

// 	execve(cmd->final_path, cmd->args, cmd->envp);
// 	perror("execve");
// 	free_cmd(cmd);
// 	free(cmd);
// 	return (1);
// }

