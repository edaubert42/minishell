/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/27 12:17:24 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Initialise une structure t_cmd à partir d'une chaîne de commande utilisateur
// - Alloue la structure, split la commande en arguments, récupère le path, initialise les fichiers
// - Gère les erreurs à chaque étape
// - Retourne un pointeur sur la structure prête à être utilisée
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
	cmd->infile.fd = -1;
	cmd->outfile.fd = -1;
	return cmd;
}

// Fonction exécutée par le processus enfant
// - Gère les redirections si elles sont définies
// - Duplique les descripteurs de fichiers vers stdin/stdout
// - Ferme les descripteurs inutiles et exécute la commande avec execve
// - Quitte avec message d'erreur si execve échoue
void	child_exec(t_cmd *cmd, int in_fd, int out_fd, int pipe_fd[2])
{
	if (cmd->infile.fd != -1)
		in_fd = cmd->infile.fd;
	if (cmd->outfile.fd != -1)
		out_fd = cmd->outfile.fd;
	if_not_int(dup2(in_fd, STDIN_FILENO) != -1, cmd, "Error: dup2 in");
	if_not_int(dup2(out_fd, STDOUT_FILENO) != -1, cmd, "Error: dup2 out");

	if (in_fd != STDIN_FILENO)
		if_not_int(close(in_fd), cmd, "Error: close in_fd");
	if (out_fd != STDOUT_FILENO)
		if_not_int(close(out_fd), cmd, "Error: close out_fd");

	close(pipe_fd[0]);
	close(pipe_fd[1]);

	execve(cmd->final_path, cmd->args, cmd->envp);
	perror("execve");
	exit_error(cmd, "Error: execve failed");
}

// Gère l'exécution de deux commandes chaînées via un pipe
// - Crée un pipe, ouvre les fichiers si nécessaire, fork deux processus
// - Chaque processus exécute sa commande via child_exec
// - Attend la fin des deux processus et ferme les pipes
void	pipe_cmds(t_cmd *cmd1, t_cmd *cmd2)
{
	int		pipe_fd[2];
	pid_t	pid1, pid2;

	if_not_int(pipe(pipe_fd) != -1, NULL, "Error: pipe failed");
	if_not_int(cmd1->infile.name != NULL, cmd1, "No input file for cmd1");
	if (cmd1->infile.name)
		open_infile(&cmd1->infile);
	if (cmd2->outfile.name)
		open_outfile(&cmd2->outfile);
	pid1 = fork();
	if_not_int(pid1 != -1, NULL, "Error: fork 1 failed");
	if (pid1 == 0)
		child_exec(cmd1, STDIN_FILENO, pipe_fd[1], pipe_fd);
	pid2 = fork();
	if_not_int(pid2 != -1, NULL, "Error: fork 2 failed");
	if (pid2 == 0)
		child_exec(cmd2, pipe_fd[0], STDOUT_FILENO, pipe_fd);
	clean_wait(cmd1);
	clean_wait(cmd2);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
}

// Attend la fin d'exécution d'un processus et ferme les fichiers s'ils sont ouverts
// - Ferme les fichiers infile et outfile s'ils ont été ouverts
// - Utilise waitpid pour attendre la fin des processus
// - Retourne le code de sortie du dernier processus
int	clean_wait(t_cmd *cmd)
{
	int	status;

	if (cmd->infile.fd > 0)
		close(cmd->infile.fd);
	if (cmd->outfile.fd > 0)
		close(cmd->outfile.fd);
	while (waitpid(-1, &status, 0) > 0)
		;
	return (WEXITSTATUS(status));
}
