/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/01 19:58:14 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

typedef struct s_prompt	t_prompt;
typedef struct s_cmd	t_cmd;
typedef struct s_file	t_file;

// exec_cmd.c
void	child_exec(t_cmd *cmd, t_prompt *prompt, int pipe_fd[2]);
int		pipe_cmds(t_prompt *prompt);
int		clean_wait(t_cmd *head, int count);
int		cmd_len(t_prompt *prompt);

// exec_external.c
void	handle_exec_error(const char *cmd_name, t_cmd *cmd);
void	exec_external(t_cmd *cmd, t_prompt *prompt);
int		is_explicit_path(const char *name);
void	setup_redirections(t_cmd *cmd);
int		check_explicit_path(const char *path, \
		const char *name, t_prompt *prompt, t_cmd *cmd);
int		check_directory_in_path(const char *path, \
		const char *name, t_prompt *prompt, t_cmd *cmd);

// exec_files.c
void	open_infile(t_file *f, t_cmd *cmd);
void	open_outfile(t_file *f, int append_mode, t_cmd *cmd);
void	close_file(t_file *f);

// exec_heredoc.c
int		create_heredoc(char *delimiter, char *filename, t_prompt *prompt);
char	*generate_heredoc_name(t_prompt *prompt);
void	start_heredoc(t_token *cur, t_cmd *cur_cmd, t_prompt *prompt);

// exec_path.c
void	get_path_from_env(t_cmd *cmd, char **env);
void	search_path(t_cmd *cmd, char **env);
void	concat_full_path(t_cmd *cmd, char *dir, char *arg);

//exec_pipe.c
void	close_pipes(int **pipes, int count);
void	free_pipes(int **pipes, int count);
int		**create_pipes(int count);
int		pipe_cmds(t_prompt *prompt);

// exec_utils.c
void	if_not(void *ptr, t_cmd *cmd, char *msg);
void	if_not_int(int status, const char *what, t_prompt *prompt, t_cmd *cmd);
void	exit_error(t_cmd *cmd, char *msg);
int		report_error(const char *what, t_prompt *prompt, t_cmd *cmd);
void	report_cmd_not_found(const char *cmd, t_prompt *prompt, t_cmd *cur_cmd);
void	close_all_fd(void);

// exec.c
void	execute(t_prompt *prompt);
int		only_spaces_tab(char *str);

#endif
