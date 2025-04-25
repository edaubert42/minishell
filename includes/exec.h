/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/25 15:58:04 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

typedef struct s_prompt	t_prompt;
typedef struct s_cmd	t_cmd;
typedef struct s_file	t_file;

#define FORCE_HEREDOC_RAW 1


// exec_cmd.c
void	child_exec(t_cmd *cmd, t_prompt *prompt, int in_fd, int out_fd, int pipe_fd[2]);
int		pipe_cmds(t_prompt *prompt);
int 	clean_wait(t_cmd *head, int count);
int		cmd_len(t_prompt *prompt);

// exec_heredoc.c
char	*resolve_heredoc_delimiter(t_prompt *prompt, char *cur_value);
int		create_heredoc(char *delimiter, char *filename, t_prompt *prompt);
char	*generate_heredoc_name(t_prompt *prompt);
void	sigint_heredoc_handler(int sig);

// exec_path.c
void	get_path_from_env(t_cmd *cmd, char **env);
void	search_path(t_cmd *cmd, char **env);
void	concat_full_path(t_cmd *cmd, char *dir, char *arg);

//exec_pipe.c
void	close_pipes(int **pipes, int count);
void	free_pipes(int **pipes, int count);
int		**create_pipes(int count);

// exec_utils.c
void	if_not(void *ptr, t_cmd *cmd, char *msg);
void 	if_not_int(int status, const char *what, t_prompt *prompt);
void	exit_error(t_cmd *cmd, char *msg);
void	open_infile(t_file *f);
void 	open_outfile(t_file *f, int append_mode);
void	close_file(t_file *f);
int		str_contains_quotes(char *str);
int 	report_error(const char *what, t_prompt *prompt);
void 	report_cmd_not_found(const char *cmd, t_prompt *prompt);

// exec.c
void	execute(t_prompt *prompt);

// exec_extenal.c
void 	handle_exec_error(const char *cmd_name);
void	exec_external(t_cmd *cmd, t_prompt *prompt);

#endif
