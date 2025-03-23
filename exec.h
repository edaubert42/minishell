/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/23 14:00:52 by jbensimo         ###   ########.fr       */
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

typedef struct s_path
{
	char	*raw;
	char	**paths;
	char	*full;
}	t_path;

typedef struct s_file
{
	char	*name;
	int		fd;
} t_file;

typedef struct s_cmd
{
	char	*cmd_user;
	char	**args; // Recup du parsing
	char	*final_path;
	char	**envp;
	t_file	infile;
	t_file	outfile;
	t_path	path_info;
	int		cmd_free;
}	t_cmd;

// exec_cmd.c
t_cmd	*init_cmd(char *input, char **envp);
void	child_exec(t_cmd *cmd, int in_fd, int out_fd);
void	pipe_cmds(t_cmd *cmd1, t_cmd *cmd2);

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

#endif
