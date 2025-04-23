/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:20:30 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/23 14:58:51 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	*get_var_value(char *var_name, char **env)
{
	int	i;
	int	len;

	if (!env || !*env || !var_name)
		return (free(var_name), ft_strdup(""));
	len = ft_strlen(var_name);
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], var_name, len) == 0
			&& env[i][len] == '=')
		{	
			free(var_name);
			return (ft_strdup(env[i] + len + 1));
		}
		i++;
	}
	free(var_name);
	return (ft_strdup(""));
}

int	find_var_end(char *token, int start)
{
	if (token[start] == '$')
		start++;
	if (token[start] && ((token[start] == '\'' || token[start] == '"') && token[start + 1]))
		return (start);
	if (token[start] && ft_isdigit(token[start]))
		return (start + 1);
	while (token[start] && (ft_isalnum(token[start]) || token[start] == '_' ))
		start++;
	return (start);
}

char	*special_char_var(char *token, int i, t_prompt prompt)
{
	char	*new_token;
	char	*var_value;

	if (token[i + 1] == 'U')
	{	
		var_value = ft_strdup("110886");
		new_token = switch_content(token, i, i + 4, var_value);
		return (new_token);
	}
	else if (token[i + 1] == '$')
		var_value = ft_itoa(prompt.pid_minishell);
	else
		var_value = ft_itoa(prompt.exit_code);
	new_token = switch_content(token, i, i + 2, var_value);
	return (new_token);
}

char	*replace_by_var(char *token, int *i, t_prompt *prompt)
{
	int		end;
	char	*var_name;
	char	*var_value;
	char	*new_token;

	if (token[*i + 1] == '$' || token[*i + 1] == '?'
		|| (!ft_strncmp(&token[*i + 1], "UID", 3)
			&& !ft_isalnum(token[*i + 4])))
	{
		new_token = special_char_var(token, *i, *prompt);
		*i = *i + 1;
		return (new_token);
	}
	end = find_var_end(token, *i + 1);
	var_name = ft_substr(token, *i + 1, end - (*i + 1));
	var_value = get_var_value(var_name, prompt->env);
	new_token = switch_content(token, *i, end, var_value);
	return (new_token);
}

static void	skip_quotes(char *str, int *i, int *in_dquote)
{
	if (str[*i] == '"')
	{	
		*in_dquote = !*in_dquote;
		(*i)++;
	}
	else if (str[*i] == '\'' && !(*in_dquote))
	{
		(*i)++;
		while (str[*i] && str[*i] != '\'')
			(*i)++;
		if (str[*i])
			(*i)++;
	}
}	

int	is_not_file(int type)
{
	if (type == FILE_IN_NAME)
		return (0);
	if (type == FILE_OUT_NAME)
		return (0);
	if (type == FILE_APPEND_NAME)
		return (0);
	if (type == HEREDOC_DELIM)
		return (0);
	return (1);
}

void	handle_var(t_token **token, t_prompt *prompt)
{
	t_token	*cur = *token;
	int		i, in_dquote;

	while (cur)
	{
		// if (cur->no_expand || cur->type == HEREDOC_DELIM)
		// {
		// 	printf("🔒 TOKEN NON EXPANSÉ : [%s]\n", cur->value);
		// 	cur = cur->next;
		// 	continue;
		// }

		i = 0;
		in_dquote = 0;
		while (cur->value[i]) //&& cur->type != HEREDOC_DELIM)
		{
			skip_quotes(cur->value, &i, &in_dquote);
			if (cur->value[i] == '$' && cur->value[i + 2]
				&& (cur->value[i + 1] == '\''
					|| cur->value[i + 1] == '"'
					|| ft_isdigit(cur->value[i + 1])))
				cur->value = replace_by_var(cur->value, &i, prompt);
			if (cur->value[i] == '$' && cur->value[i + 1]
				&& cur->type != HEREDOC_DELIM && (ft_isalnum(cur->value[i + 1])
					|| cur->value[i + 1] == '$' || cur->value[i + 1] == '?'))
				cur->value = replace_by_var(cur->value, &i, prompt);
			else if (cur->value[i])
				i++;
		}
		cur = cur->next;
	}
}

char	*handle_var_heredoc(char *line, t_prompt *prompt)
{
	char	*value = line;
	int		i, in_dquote;

	i = 0;
	in_dquote = 0;
	while (value[i])
	{
		skip_quotes(value, &i, &in_dquote);
		if (value[i] == '$' && (value[i + 1] == '\''
				|| value[i + 1] == '"' || ft_isdigit(value[i + 1])))
			value = replace_by_var(value, &i, prompt);
		else if (value[i] == '$' && value[i + 1]
			&& (ft_isalnum(value[i + 1])
				|| value[i + 1] == '$' || value[i + 1] == '?'))
			value = replace_by_var(value, &i, prompt);
		else if (value[i])
			i++;
	}
	return (value);
}
