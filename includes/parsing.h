/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:22:52 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/21 16:09:05 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/04/07 12:09:16 by edaubert         ###   ########.fr       */
>>>>>>> Edouard
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# define _POSIX_C_SOURCE 200809L
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/wait.h>
# include "../libft/libft.h"
# include <signal.h>
# include "builtin_ed.h"

extern int	g_signal;

typedef enum type
{
	NONE,
	ARG,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	REDIR_HEREDOC,
	REDIR_APPEND,
	FILE_IN_NAME,
	HEREDOC_DELIM,
	FILE_OUT_NAME,
	FILE_APPEND_NAME,
}			t_type;

typedef struct s_token
{
	char			*value;
	t_type			type;
	struct s_token	*next;
}				t_token;


// ajouter t_path + char *final_path
typedef struct s_cmd
{
	char			**args;
	int				arg_count;
	char			**input_file;
	char			**output_file;
	int				append_mode;
	char			*heredoc_delim;
	struct s_cmd	*next;
}				t_cmd;

typedef struct s_prompt
{
	t_cmd	*cmd;
	char	*input;
	char	**env;
	int		running;
	int		exit_code;
	pid_t	pid;
}				t_prompt;

char	**free_tab_parsing(char **tab);
char	*find_var(char *var, char **env);
void	handle_var(t_token **token, t_prompt *prompt);
void	print_list(t_token *tokens);
void	add_token(t_token **head, char *value);
void	free_tokens(t_token *tokens);
char	*ft_chardup(char c, int nb);
void	parse_special_char(t_token **tokens);
void	add_special_char(t_token **token, char *value, int *i);
void	add_substr_token(t_token **tokens, char *str, int start, int end);
char	*switch_content(char *token, int start, int end, char *value);
void	token_type_operator(t_token *tokens);
void	define_cmds(t_cmd **cmd, t_token *token);
void	print_cmd(t_cmd *cmd);
void	token_type_args_files(t_token *tokens);
void	free_cmds(t_cmd *cmd);
void	init_args(t_cmd **cmd, t_token *token);
void	add_redir_in_out(t_token *cur, t_cmd *cur_cmd);
void	add_argument(t_cmd *cmd, char *arg);
void	init_files(t_cmd **cmd, t_token *token);
void	ft_strreplace(char **str, char *new_value);
void	add_files_in_out(t_token *cur, t_cmd *cur_cmd);
void	setup_signals(void);
int		builtin_echo(t_cmd *cmd);
void	free_all(t_prompt *prompt, char *error_msg);
void	parse_input(t_prompt *prompt);
void	exec_cmds(t_prompt *prompt);
void	parse_spaces_quotes(char *input, t_token **token);
void	remove_quotes(t_cmd *cmd);
int		check_unclosed_quotes(t_prompt *prompt);

#endif