/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:47:32 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "minishell.h"

// exec_cmd.c
t_cmd	*init_cmd(char *input, char **envp);
void	child_exec(t_cmd *cmd, int in_fd, int out_fd, int pipe_fd[2]);
void	pipe_cmds(t_exec *exec);
int		clean_wait(t_cmd **cmds, int count);
int		cmd_len(t_cmd **cmds);

// exec_free.c
void	free_tab(char **tab);
void	free_cmd(t_cmd *cmd);
void	free_all_cmds(t_cmd **cmds);

// exec_path.c
void	get_path_from_env(t_cmd *cmd);
void	search_path(t_cmd *cmd);
void	concat_full_path(t_cmd *cmd, char *dir, char *arg);

//exec_pipe.c
void	close_pipes(int **pipes, int count);
void	free_pipes(int **pipes, int count);
void	free_exec(t_exec *exec);
int		**create_pipes(int count);

// exec_utils.c
void	if_not(void *ptr, t_cmd *cmd, char *msg);
void	if_not_int(int status, t_cmd *cmd, char *msg);
void	exit_error(t_cmd *cmd, char *msg);
void	open_infile(t_file *f);
void	open_outfile(t_file *f);
void	close_file(t_file *f);

// exec.c
t_cmd	**mock_cmds(int argc, char **argv, char **envp);
void	execute_all(t_cmd **cmds);
int		exec(int argc, char **argv, char **envp);


// exec_extenal.c
void	exec_external(t_cmd *cmd);


#endif
