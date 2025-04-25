/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:06:49 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/25 16:08:48 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _POSIX_C_SOURCE 200809L

extern int	g_signal;

// Libs
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <limits.h>
# include <errno.h>
# include "parsing.h"
# include "exec.h"
# include "builtin.h"

// Libft
# include "../libft/libft.h"

typedef struct stat t_stat;

typedef struct s_path
{
	char			*raw;		// valeur brute de PATH
	char			**paths;	// tableau des répertoires de PATH
	char			*full;		// chemin complet vers la commande
}	t_path;

typedef struct s_file
{
	char			*name; // nom du fichier
	int				fd; // file descriptor
	int				append_mode;
}	t_file;

typedef struct s_cmd
{
	char			**args;			// arguments découpés
	char			*final_path;	// chemin absolu de la commande
	t_file			infile;			// fichier d'entrée
	t_file			outfile;		// fichier de sortie
	t_path			path_info;		// infos liées au PATH
	int				cmd_free;		// flag de libération
	int				arg_count;
	char			**input_file;
	char			**output_file;
	int				first_file_type;
	int				append_mode;
	char			*heredoc_delim;
	int				file_error;
	t_stat     		st;				// Résultat de stat() sur args[0]
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_prompt
{
	t_cmd			*cmd;     // Tableau de commandes **
	int				**pipes;    // Tableau de pipes
	int				cmd_count;  // Nombre total de commandes
	pid_t			*pids;      // Tableau des PIDs des enfants
	pid_t			pid_minishell; // parent
	char			*input;
	char			**env;
	int				running;
	int				exit_code;
	int				heredoc_interrupted;
	int				heredoc_index;

}	t_prompt;

#endif