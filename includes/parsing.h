/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:22:52 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/30 20:00:20 by edaubert         ###   ########.fr       */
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
	int				no_expand;
	struct s_token	*next;
}				t_token;

// parsing_all.c
int		find_nb_quotes(char *str);
char	*dup_without_quotes(char *to_dup);
void	remove_quotes_token(t_token **token);
void	remove_quotes(t_prompt *prompt);
int		parse_input(t_prompt *prompt);

// parsing_check.c
int		double_redir(t_token *token);
int		not_required_char(char c);
int		check_required_char(t_prompt *prompt);
void	print_syntax_error(char *value, t_prompt *prompt);
int		parse_error(t_token *tokens, t_prompt *prompt);

// parsing_cmd_args.c
void	count_cmds(t_prompt *prompt);
void	count_args(t_prompt *prompt);
void	ft_strreplace(char **str, char *new_value);
void	add_argument(t_cmd *cmd, char *arg);
void	init_args(t_cmd **cmd, t_token *token);

// parsing_cmd_in_out_files.c
void	define_infile_outfile(t_prompt *prompt);
char	**add_file_names(char **files, char *file);
int		add_files_in_out(t_token *cur, t_cmd *cur_cmd, t_prompt *prompt);
int		count_files(t_token *token, int type);
void	init_files(t_cmd **cmd, t_token *token);

// parsing_cmd_init.c
void	add_cmd(t_cmd **cmd);
void	init_cmd(t_cmd **cmd, t_token *token);
void	add_path(t_cmd *cmd, t_prompt *prompt);
void	define_cmds(t_prompt *prompt, t_token *token);

// parsing_free.c
void	free_tab(char **tab);
void	free_tokens(t_token *tokens);
void	free_cmd(t_cmd *cmd);
void	free_cmds(t_cmd *cmd);
void	free_all(t_prompt *prompt, char *error_msg);
void	try_free(void *data);
void	delete_here_doc(void);

// parsing_expender.c
void	handle_var(t_token **token, t_prompt *prompt);
char	*handle_var_heredoc(char *line, t_prompt *prompt);
char	*switch_content(char *token, int start, int end, char *value);
char	*special_char_var(char *token, int i, t_prompt *prompt);
char	*get_var_value(char *var_name, char **env);
int		find_var_end(char *token, int start);
char	*replace_by_var(char *token, int *i, t_prompt *prompt);

// parsing_tokenization
int		skip_spaces_in_quotes(char *input, int *i);
int		find_nb_tokens(char	*input);
int		check_len_token(char *input, int i);
char	*insert_word(char *input, int start, int len);
void	parse_spaces_quotes(char *input, t_token **token);
int		is_not_operator(char *value);
void	token_type_args_files(t_token *tokens);
int		is_inside_quotes(char *value, int pos);
int		find_new_tokens(t_token *token);
t_token	*split_tokens(t_token *token);
void	insert_new_tokens(t_token *token, t_token *new_tokens);
void	parse_special_char(t_token **tokens);
void	add_special_char(t_token **token, char *value, int *i);
void	add_substr_token(t_token **tokens, char *str, int start, int end);
void	token_type_operator(t_token *tokens);
int		check_unclosed_quotes(t_prompt *prompt);
t_token	*add_token(t_token **head, char *value);
void	ft_swap(char *tmp, char **to_print, int *i);

// parsing_utils
char	*ft_chardup(char c, int nb);
char	*last_string(char **tab);
void	skip_to_next_pipe_token(t_token **token);
int		has_spaces(char *str);
void	check_first_file_type(int type, t_cmd *cmd);
int		count_pipes(t_token *token);
int		is_not_file(int type);
int		check_file_name(t_token *tokens, t_prompt *prompt);

// exec_open_files
void	file_error(char *file, t_prompt *prompt);
int		open_right_mode(char *file, int append_mode);
int		try_open_output_files(t_cmd *cmd, char *file, t_prompt *prompt);
int		try_open_input_files(t_cmd *cmd, char *file, t_prompt *prompt);
void	open_files(t_prompt *prompt, t_token *token);
// void	print_list(t_token *tokens);
// void	print_cmd(t_cmd *cmd);

#endif
