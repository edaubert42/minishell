/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 12:40:05 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/25 14:33:33 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	skip_to_next_pipe_token(t_token **token)
{
	while ((*token) && (*token)->type != PIPE)
		(*token) = (*token)->next;
}

int	has_spaces(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\t' || str[i] == ' ')
			return (1);
		i++;
	}
	return (0);
}

int		double_redir(t_token *token)
{
	t_token	*cur;

	cur = token;
	if ((!cur->next && !is_not_operator(cur->value))
		|| ((cur->type == REDIR_IN && cur->next->type != FILE_IN_NAME
				&& cur->next->type)
			|| (cur->type == REDIR_OUT && cur->next->type != FILE_OUT_NAME
				&& cur->next->type)
			|| (cur->type == REDIR_APPEND && cur->next->type != FILE_APPEND_NAME
				&& cur->next->type)
			|| (cur->type == REDIR_HEREDOC && cur->next->type != HEREDOC_DELIM
				&& cur->next->type)
			|| (cur->type == PIPE && cur->next->type == PIPE
				&& cur->next->type)))
		return (1);
	return (0);
}

int	not_required_char(char c)
{
	if (c == '\\' || c == ';' || c == '&' || c == '(' || c == ')'
		|| c == '{' || c == '}' || c == '!' || c == ':')
		return (1);
	return (0);
}

int	check_required_char(t_prompt *prompt)
{
	char	special_char;
	int		i;

	i = -1;
	while (prompt->input[++i])
	{
		if (!is_inside_quotes(prompt->input, i)
			&& not_required_char(prompt->input[i]))
		{
			special_char = prompt->input[i];
			ft_putstr_fd("minishell: syntax error: `", STDERR_FILENO);
			ft_putchar_fd(special_char, STDERR_FILENO);
			ft_putstr_fd("'\n", STDERR_FILENO);
			add_history(prompt->input);
			prompt->exit_code = 2;
			return (-1);
		}
	}
	return (0);
}

void	print_syntax_error(char *value, t_prompt *prompt)
{
	ft_putstr_fd("minishell: syntax error near `", STDERR_FILENO);
	ft_putstr_fd(value, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	prompt->exit_code = 2;
}

int	parse_error(t_token *tokens, t_prompt *prompt)
{
	t_token	*cur;

	cur = tokens;
	if (cur && cur->value && ((!cur->next && !is_not_operator(cur->value))
			|| (cur->next && cur->type == REDIR_IN
				&& cur->next->type == REDIR_OUT)))
	{	
		ft_putstr_fd("minishell: syntax error near `newline'\n", STDERR_FILENO);
		return (prompt->exit_code = 2, -1);
	}
	if (cur && cur->type == PIPE)
		return (print_syntax_error(cur->value, prompt), -1);
	while (cur)
	{
		if (cur->value && double_redir(cur))
		{
			if (cur->next)
				print_syntax_error(cur->next->value, prompt);
			else
				print_syntax_error(cur->value, prompt);
			return (-1);
		}
		cur = cur->next;
	}
	return (0);
}

void	print_list(t_token *tokens)
{
	int	i;
	const char *token_type_str[] = {
		"NONE",
		"ARG",
		"PIPE",
		"FILE_IN",
		"FILE_OUT",
		"HERE_DOC",
		"FILE_OUT_SUR",
		"OPEN_FILE",
		"LIMITOR",
		"EXIT_FILE",
		"EXIT_FILE_RET"
	};

	i = 0;
	while (tokens)
	{
		printf("[%d %s]	: %s\n", i++, \
			token_type_str[tokens->type], tokens->value);
		tokens = tokens->next;
	}
	printf("\n");
}

void	print_cmd(t_cmd *cmd)
{
	int		i;
	int		n;
	t_cmd	*cur;

	i = 0;
	cur = cmd;
	while (cur)
	{
		n = 0;
		printf("full command [%d] : ", i++);
		if (cur->args)
		{
			while (cur->args[n])
				printf("[%s] ", cur->args[n++]);
		}
		else
			printf("NO ARGS\n");
		printf("\n");
		n = 0;
		if (cur->input_file)
		{
			printf("Nom des infiles : ");
			while (cur->input_file[n])
				printf("[%s] ", cur->input_file[n++]);
			printf("\n");
		}
		n = 0;
		if (cur->output_file)
		{
			printf("Nom des outfiles : ");
			while (cur->output_file[n])
				printf("[%s] ", cur->output_file[n++]);
			printf("\n");
		}
		printf("infile effectif : %s\n", cur->infile.name);
		printf("outfile effectif : %s\n", cur->outfile.name);
		printf("Append mode : %d\n\n", cur->append_mode);
		cur = cur->next;
	}
}
