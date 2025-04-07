/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<< HEAD:minishell.h
/*   Created: 2025/03/23 11:06:49 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:10:27 by jbensimo         ###   ########.fr       */
=======
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:48:12 by edaubert         ###   ########.fr       */
>>>>>>> refs/remotes/origin/dev:includes/exec.h
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// Libs
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
<<<<<<< HEAD:minishell.h
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <limits.h>

// Libft
# include "libft/libft.h"
=======
# include <stdio.h>
# include "../libft/libft.h"
>>>>>>> refs/remotes/origin/dev:includes/exec.h


typedef struct s_path
{
	char	*raw;		// valeur brute de PATH
	char	**paths;	// tableau des répertoires de PATH
	char	*full;		// chemin complet vers la commande
} t_path;


typedef struct s_file
{
	char	*name; // nom du fichier
	int		fd;   // file descriptor
} t_file;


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

//# include "parsing.h"

#endif