/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 11:06:49 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/02 11:08:55 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _POSIX_C_SOURCE 200809L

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
# include <dirent.h>
# include <sys/ioctl.h>
# include "parsing.h"
# include "exec.h"
# include "builtin.h"

// Libft
# include "../libft/libft.h"

extern int			g_signal;
typedef struct stat	t_stat;

typedef struct s_path
{
	char			*raw;
	char			**paths;
	char			*full;
}	t_path;

typedef struct s_file
{
	char			*name;
	int				fd;
}	t_file;

typedef struct s_cmd
{
	char			**args;
	char			*final_path;
	t_file			infile;
	t_file			outfile;
	t_path			path_info;
	int				cmd_free;
	int				arg_count;
	char			**input_file;
	char			**output_file;
	int				first_file_type;
	int				append_mode;
	char			*heredoc_delim;
	int				file_error;
	int				exit_code;
	int				executed;
	t_stat			st;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_prompt
{
	t_cmd			*cmd;
	int				**pipes;
	int				cmd_count;
	pid_t			*pids;
	pid_t			pid_minishell;
	char			*input;
	char			**env;
	int				running;
	int				exit_code;
	int				heredoc_interrupted;
	int				heredoc_index;

}	t_prompt;

void	interactive_signal_handler(int sig);
void	execution_signal_handler(int sig);
void	setup_interactive_signals(void);
void	setup_execution_signals(void);
void	sigint_heredoc_handler(int sig);

#endif
