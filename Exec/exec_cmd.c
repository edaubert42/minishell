/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:54:18 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/17 21:13:58 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Initialise une structure t_cmd à partir d'une chaîne de commande utilisateur
// - Alloue la structure, split la commande en arguments, récupère le path, initialise les fichiers
// - Gère les erreurs à chaque étape
// - Retourne un pointeur sur la structure prête à être utilisée
// t_cmd	*init_cmd(char *input, char **envp)
// {
// 	t_cmd *cmd = ft_calloc(1, sizeof(t_cmd));
// 	if_not(cmd, NULL, "Error: malloc cmd");
// 	cmd->cmd_user = ft_strdup(input);
// 	if_not(cmd->cmd_user, cmd, "Error: strdup");
// 	cmd->args = ft_split(cmd->cmd_user, ' ');
// 	if_not(cmd->args, cmd, "Error: split");
// 	cmd->envp = envp;
// 	if (!cmd->args[0] || cmd->args[0][0] == '\0')
// 		exit_error(cmd, "Empty command");
// 	search_path(cmd);
// 	if_not(cmd->final_path, cmd, "Command not found");
// 	cmd->infile.fd = -1;
// 	cmd->outfile.fd = -1;
// 	return cmd;
// }

void	debug_print_env(char **env)
{
    int i = 0;
    printf("DEBUG: ENV dump before execve:\n");
    while (env[i])
    {
        printf("  env[%d] = [%s]\n", i, env[i]);
        i++;
    }
    fflush(stdout);
}

void	dispatch_builtin_cmd(t_cmd *cmd, t_prompt *prompt)
{
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		builtin_echo(cmd, prompt);
	else if (ft_strcmp(cmd->args[0], "cd") == 0)
		builtin_cd(cmd, prompt->env);
	else if (ft_strcmp(cmd->args[0], "pwd") == 0)
		builtin_pwd(cmd);
	else if (ft_strcmp(cmd->args[0], "export") == 0)
		builtin_export(cmd, &prompt->env);
	else if (ft_strcmp(cmd->args[0], "unset") == 0)
		builtin_unset(cmd, &prompt->env);
	else if (ft_strcmp(cmd->args[0], "env") == 0)
		builtin_env(prompt->env);
	else if (ft_strcmp(cmd->args[0], "exit") == 0)
		builtin_exit(cmd, prompt);
}

// Fonction exécutée par le processus enfant
// - Gère les redirections si elles sont définies
// - Duplique les descripteurs de fichiers vers stdin/stdout
// - Ferme les descripteurs inutiles et exécute la commande avec execve
// - Quitte avec message d'erreur si execve échoue
void	child_exec(t_cmd *cmd, t_prompt *prompt, int in_fd, int out_fd, int pipe_fd[2])
{
	fprintf(stderr, "DEBUG child_exec called for cmd = %s\n", cmd->args ? cmd->args[0] : "NULL");

	if (cmd->infile.fd != -1)
		in_fd = cmd->infile.fd;
	if (cmd->outfile.fd != -1)
		out_fd = cmd->outfile.fd;

	if_not_int(dup2(in_fd, STDIN_FILENO) != -1, cmd, "Error: dup2 in\n");
	if_not_int(dup2(out_fd, STDOUT_FILENO) != -1, cmd, "Error: dup2 out\n");

	if (in_fd != STDIN_FILENO)
		if_not_int(close(in_fd), cmd, "Error: close in_fd\n");
	if (out_fd != STDOUT_FILENO)
		if_not_int(close(out_fd), cmd, "Error: close out_fd\n");

	close(pipe_fd[0]);
	close(pipe_fd[1]);

	if (cmd->args)
	{
		int k = 0;
		while (cmd->args[k])
		{
			printf("DEBUG  args[%d] = [%s]\n", k, cmd->args[k]);
			k++;
		}
		fflush(stdout);
	}

	if (is_builtin(cmd))
	{
		dispatch_builtin_cmd(cmd, prompt);
		exit(0);
	}

	if (!cmd->final_path)
		exit_error(cmd, "Command not found\n");

	printf("DEBUG: execve with %s\n", cmd->final_path);

	execve(cmd->final_path, cmd->args, prompt->env);
	perror("execve");
	exit_error(cmd, "Error: execve failed\n");
}


// Gère l'exécution de deux commandes chaînées via un pipe
// - Crée un pipe, ouvre les fichiers si nécessaire, fork deux processus
// - Chaque processus exécute sa commande via child_exec
// - Attend la fin des deux processus et ferme les pipes
void	pipe_cmds(t_prompt *prompt)
{
	int		i;
	pid_t	pid;
	int		in_fd;
	int		out_fd;

	i = 0;
	while (i < prompt->cmd_count)
	{
		in_fd = (i == 0) ? STDIN_FILENO : prompt->pipes[i - 1][0];
		out_fd = (i == prompt->cmd_count - 1) ? STDOUT_FILENO : prompt->pipes[i][1];

		if (prompt->cmd[i].infile.name)
			open_infile(&prompt->cmd[i].infile);
		if (prompt->cmd[i].outfile.name)
			open_outfile(&prompt->cmd[i].outfile);

		if (!prompt->cmd[i].args || !prompt->cmd[i].args[0])
			exit_error(NULL, "Error: missing command in pipe\n");

		pid = fork();
		if (pid == -1)
			exit_error(NULL, "Error: fork failed\n");
		if (pid == 0)
			child_exec(&prompt->cmd[i], prompt, in_fd, out_fd, prompt->pipes[i]);

		i++;
	}
	close_pipes(prompt->pipes, prompt->cmd_count - 1);
	clean_wait(&prompt->cmd, prompt->cmd_count);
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
