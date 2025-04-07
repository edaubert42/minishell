/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 12:20:30 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 19:18:52 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	*get_var_value(char *var_name, char **env)
{
	int	i;
	int	len;

	if (!env || !var_name)
		return (ft_strdup(""));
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
	return (ft_strdup(""));
}

int	find_var_end(char *token, int start)
{
	if (token[start] == '$')
		start++;
	while (token[start] && (ft_isalnum(token[start]) || token[start] == '_' ))
		start++;
	return (start);
}

char	*special_char_var(char *token, int i, t_prompt prompt)
{
	char	*new_token;
	char	*var_value;

	if (token[i + 1] == '$')
		var_value = ft_itoa(prompt.pid_minishell);
	else
		var_value = ft_itoa(prompt.pid_minishell);
	new_token = switch_content(token, i, i + 1, var_value);
	return (new_token);
}

char	*replace_by_var(char *token, int i, t_prompt *prompt)
{
	int		end;
	char	*var_name;
	char	*var_value;
	char	*new_token;

	if (token[i + 1] == '$' || token[i + 1] == '?')
	{
		new_token = special_char_var(token, i, *prompt);
		return (new_token);
	}
	end = find_var_end(token, i + 1);
	var_name = ft_substr(token, i + 1, end - (i + 1));
	var_value = get_var_value(var_name, prompt->env);
	new_token = switch_content(token, i, end, var_value);
	return (new_token);
}

void	handle_var(t_token **token, t_prompt *prompt)
{
	int		i;
	t_token	*cur;

	cur = *token;
	while (cur)
	{
		i = -1;
		while (cur->value[++i])
		{
			if (cur->value[i] == '\'')
			{
				i++;
				while (cur->value[i] && cur->value[i] != '\'')
					i++;
			}
			else if (cur->value[i] == '$' && cur->value[i + 1] == '"')
				i++;
			else if (cur->value[i] == '$' && cur->value[i + 1]
				&& (ft_isalnum(cur->value[i + 1])
					|| cur->value[i + 1] == '$' || cur->value[i + 1] == '?'))
				cur->value = replace_by_var(cur->value, i, prompt);
		}
		cur = cur->next;
	}
}
