/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:22:52 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/17 21:31:07 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "minishell.h"

typedef struct s_prompt	t_prompt;
typedef struct s_cmd	t_cmd;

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
void	define_cmds(t_prompt *prompt, t_token *token);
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
void	free_all(t_prompt *prompt, char *error_msg);
int		parse_input(t_prompt *prompt); // Changement ici
void	exec_cmds(t_prompt *prompt);
void	parse_spaces_quotes(char *input, t_token **token);
void	remove_quotes(t_prompt *cmd);
int		check_unclosed_quotes(t_prompt *prompt);
char	*last_string(char **tab);
void	count_args(t_prompt *prompt);
void	count_cmds(t_prompt *prompt);
void	define_infile_outfile(t_prompt *prompt);
void	open_files(t_prompt *prompt);
int		check_required_char(t_prompt *prompt);
int		parse_error(t_token *tokens, t_prompt *prompt);
int		is_not_operator(char *value);
int		is_inside_quotes(char *value, int pos);
int		is_not_file(int type);

#endif