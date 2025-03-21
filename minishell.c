/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 11:24:15 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **envp)
{
	t_cmd	*cmd;

	(void)argc;
	(void)argv;
	cmd = ft_calloc(1, sizeof(t_cmd));
	if_not(cmd, NULL, "Erreur : malloc cmd\n");
	cmd->cmd_user = ft_strdup("ls -l");
	if_not(cmd->cmd_user, cmd, "Erreur : malloc cmd_user\n");
	cmd->args = ft_split(cmd->cmd_user, ' ');
	if_not(cmd->args, cmd, "Erreur : split cmd_user\n");
	cmd->envp = envp;
	search_path(cmd);
	if_not(cmd->final_path, cmd, "Commande introuvable\n");
	execve(cmd->final_path, cmd->args, cmd->envp);
	perror("execve");
	free_cmd(cmd);
	free(cmd);
	return (1);
}

