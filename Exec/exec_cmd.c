/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/22 18:52:30 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Fonction exécutée par le processus enfant
// - Gère les redirections si elles sont définies
// - Duplique les descripteurs de fichiers vers stdin/stdout
// - Ferme les descripteurs inutiles et exécute la commande avec execve
// - Quitte avec message d'erreur si execve échoue
void	child_exec(t_cmd *cmd, t_prompt *prompt, int in_fd, int out_fd, int pipe_fd[2])
{

	if (cmd->infile.fd != -1)
		in_fd = cmd->infile.fd;
	if (cmd->outfile.fd != -1)
		out_fd = cmd->outfile.fd;

	if (dup2(in_fd, STDIN_FILENO) == -1)
		perror("dup2 in");

	if (dup2(out_fd, STDOUT_FILENO) == -1)
		perror("dup2 out");


	if (in_fd != STDIN_FILENO && in_fd >= 0)
		if_not_int(close(in_fd), cmd, "Error: close in_fd\n");

	if (out_fd != STDOUT_FILENO && out_fd >= 0)
		if_not_int(close(out_fd), cmd, "Error: close out_fd\n");


	close(pipe_fd[0]);
	close(pipe_fd[1]);

	if (cmd->args)
	{
		int k = 0;
		while (cmd->args[k])
			k++;
		fflush(stdout);
	}

	if (is_builtin(cmd))
	{
		dispatch_builtin(prompt);
		exit(0);
	}

	if (!cmd->final_path)
	{
		// fprintf(stderr, "DEBUG Error: final_path is NULL for [%s]\n", cmd->args ? cmd->args[0] : "NULL");
		exit_error(cmd, "Command not found\n");
	}

	execve(cmd->final_path, cmd->args, prompt->env);
	perror("execve");
	exit_error(cmd, "Error: execve failed\n");
}


// Gère l'exécution de deux commandes chaînées via un pipe
// - Crée un pipe, ouvre les fichiers si nécessaire, fork deux processus
// - Chaque processus exécute sa commande via child_exec
// - Attend la fin des deux processus et ferme les pipes
void pipe_cmds(t_prompt *prompt)
{
    t_cmd  *current = prompt->cmd;
    int   **pipes  = prompt->pipes;
    int     i       = 0;
    pid_t   pid;
    int     in_fd;
    int     out_fd;

    while (current)
    {
        /* calcul de in_fd */
        if (i == 0)
            in_fd = STDIN_FILENO;
        else
            in_fd = pipes[i - 1][0];

        /* calcul de out_fd */
        if (i == prompt->cmd_count - 1)
            out_fd = STDOUT_FILENO;
        else
            out_fd = pipes[i][1];

        /* ouvrir les fichiers si besoin */
        if (current->infile.name)
            open_infile(&current->infile);
        if (current->outfile.name)
            open_outfile(&current->outfile);

        /* fork et exécution */
        pid = fork();
        if (pid == -1)
            exit_error(NULL, "Error: fork failed\n");
        if (pid == 0)
            child_exec(current, prompt, in_fd, out_fd, pipes[i]);

        /* avancer dans la liste */
        current = current->next;
        i++;
    }

    /* fermer tous les tubes et attendre les enfants */
    close_pipes(pipes, prompt->cmd_count - 1);
    clean_wait(prompt->cmd, prompt->cmd_count);
}

// Attend la fin d'exécution d'un processus et ferme les fichiers s'ils sont ouverts
// - Ferme les fichiers infile et outfile s'ils ont été ouverts
// - Utilise waitpid pour attendre la fin des processus
// - Retourne le code de sortie du dernier processus
int clean_wait(t_cmd *head, int count)
{
    t_cmd *cur = head;
    int    i = 0;
    int    status;
    int    last_status = 0;

    /* Ferme infile/outfile pour les count premières commandes */
    while (cur && i < count)
    {
        close_file(&cur->infile);
        close_file(&cur->outfile);
        cur = cur->next;
        i++;
    }

    /* Attend tous les enfants */
    while (wait(&status) > 0)
        last_status = status;

    return (WEXITSTATUS(last_status));
}


// compte le nombre de commandes
int	cmd_len(t_prompt *prompt)
{
	int i = 0;
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{	
		i++;
		cur = cur->next;
	}
	return (i);
}
