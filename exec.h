/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/31 17:24:55 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include "libft/libft.h"

// Contient les infos relatives au PATH de l'environnement
// - raw : valeur brute ("/usr/bin:/bin")
// - paths : tableau des chemins splités
// - full : chemin complet vers la commande trouvée
typedef struct s_path
{
	char	*raw;		// valeur brute de PATH
	char	**paths;	// tableau des répertoires de PATH
	char	*full;		// chemin complet vers la commande
} t_path;

// Représente un fichier redirigé (entrée ou sortie)
// - name : nom du fichier
// - fd : descripteur de fichier ouvert
typedef struct s_file
{
	char	*name; // nom du fichier
	int		fd;   // file descriptor
} t_file;

// Structure principale d'une commande shell
// - cmd_user : ligne de commande tapée
// - args : tableau d'arguments (split)
// - final_path : chemin absolu de la commande
// - envp : copie de l'env
// - infile / outfile : fichiers d'entrée/sortie
// - path_info : infos liées au PATH
// - cmd_free : flag pour éviter double free
typedef struct s_cmd
{
	char	*cmd_user;     // ligne de commande initiale
	char	**args;        // arguments découpés
	char	*final_path;   // chemin absolu de la commande
	char	**envp;        // environnement
	t_file	infile;        // fichier d'entrée
	t_file	outfile;       // fichier de sortie
	t_path	path_info;     // infos liées au PATH
	int		cmd_free;      // flag de libération
	//t_cmd   **cmds;        // Tableau de commandes
} t_cmd;

typedef struct s_exec
{
	t_cmd	**cmds;     // Tableau de commandes
	int		**pipes;    // Tableau de pipes
	int		cmd_count;  // Nombre total de commandes
	pid_t	*pids;      // Tableau des PIDs des enfants
} t_exec;

// exec_cmd.c
t_cmd	*init_cmd(char *input, char **envp);
void	child_exec(t_cmd *cmd, int in_fd, int out_fd, int pipe_fd[2]);
void	pipe_cmds(t_exec *exec);
int		clean_wait(t_cmd **cmds, int count);

// free.c
void	free_tab(char **tab);
void	free_cmd(t_cmd *cmd);

// path.c
void	get_path_from_env(t_cmd *cmd);
void	search_path(t_cmd *cmd);
void	concat_full_path(t_cmd *cmd, char *dir, char *arg);

// utils.c
void	if_not(void *ptr, t_cmd *cmd, char *msg);
void	if_not_int(int status, t_cmd *cmd, char *msg);
void	exit_error(t_cmd *cmd, char *msg);
void	open_infile(t_file *f);
void	open_outfile(t_file *f);
void	close_file(t_file *f);

//pipe.c
void	close_pipes(int **pipes, int count);
void	free_pipes(int **pipes, int count);
void	free_exec(t_exec *exec);


#endif
