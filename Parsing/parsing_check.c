/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_check.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 16:13:34 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 21:18:41 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	double_redir(t_token *token)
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
