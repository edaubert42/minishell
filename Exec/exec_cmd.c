/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 13:07:58 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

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
void	pipe_cmds(t_exec *exec)
{
	int		i;
	pid_t	pid;
	int		in_fd;
	int		out_fd;

	i = 0;
	while (i < exec->cmd_count)
	{
		in_fd = (i == 0) ? STDIN_FILENO : exec->pipes[i - 1][0];
		out_fd = (i == exec->cmd_count - 1) ? STDOUT_FILENO : exec->pipes[i][1];

		if (exec->cmds[i]->infile.name)
			open_infile(&exec->cmds[i]->infile);
		if (exec->cmds[i]->outfile.name)
			open_outfile(&exec->cmds[i]->outfile);

		pid = fork();
		if_not_int(pid != -1, NULL, "Error: fork failed");
		if (pid == 0)
			child_exec(exec->cmds[i], in_fd, out_fd, exec->pipes[i]);

		i++;
	}
	close_pipes(exec->pipes, exec->cmd_count - 1);
	clean_wait(exec->cmds, exec->cmd_count);
}


// Attend la fin d'exécution d'un processus et ferme les fichiers s'ils sont ouverts
// - Ferme les fichiers infile et outfile s'ils ont été ouverts
// - Utilise waitpid pour attendre la fin des processus
// - Retourne le code de sortie du dernier processus
int	clean_wait(t_cmd **cmds, int count)
{
	int	i = 0;
	int	status;
	int	last_status = 0;

	while (i < count)
	{
		close_file(&cmds[i]->infile);
		close_file(&cmds[i]->outfile);
		i++;
	}
	while (wait(&status) > 0)
		last_status = status;
	return (WEXITSTATUS(last_status));
}

// compte le nombre de commandes
int	cmd_len(t_cmd **cmds)
{
	int i = 0;

	while (cmds[i])
		i++;
	return (i);
}
