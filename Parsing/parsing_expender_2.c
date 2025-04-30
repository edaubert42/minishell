/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 18:01:08 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/30 15:47:48 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	*switch_content(char *token, int start, int end, char *value)
{
	char	*before_var;
	char	*after_var;
	char	*tmp;
	char	*full_token;

	before_var = ft_substr(token, 0, start);
	after_var = ft_substr(token, end, ft_strlen(token));
	tmp = ft_strjoin(before_var, value);
	full_token = ft_strjoin(tmp, after_var);
	free(tmp);
	free(token);
	free(before_var);
	free(after_var);
	free(value);
	return (full_token);
}

char	*special_char_var(char *token, int i, t_prompt *prompt)
{
	char	*new_token;
	char	*var_value;

	var_value = NULL;
	if (token[i + 1] == 'U')
	{
		var_value = ft_strdup("110886");
		new_token = switch_content(token, i, i + 4, var_value);
		return (new_token);
	}
	else if (token[i + 1] == '$')
		var_value = ft_itoa(prompt->pid_minishell);
	else if (token[i + 1] == '?')
		var_value = ft_itoa(prompt->exit_code);
	new_token = switch_content(token, i, i + 2, var_value);
	return (new_token);
}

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
	if (token[start] && ((token[start] == '\''
				|| token[start] == '"') && token[start + 1]))
		return (start);
	if (token[start] && ft_isdigit(token[start]))
		return (start + 1);
	while (token[start] && (ft_isalnum(token[start]) || token[start] == '_' ))
		start++;
	return (start);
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
		new_token = special_char_var(token, *i, prompt);
		*i = *i + 1;
		return (new_token);
	}
	end = find_var_end(token, *i + 1);
	var_name = ft_substr(token, *i + 1, end - (*i + 1));
	var_value = get_var_value(var_name, prompt->env);
	new_token = switch_content(token, *i, end, var_value);
	return (new_token);
}
