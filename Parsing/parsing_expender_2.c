/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 18:01:08 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/27 20:10:06 by YonathanetS      ###   ########.fr       */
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

int	str_contains_quotes(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == '\'' || str[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

char	*expand_variables(char *str, t_prompt *prompt)
{
	int		i;
	int		j;
	int		k;
	char	*result;
	char	*token;
	char	*expanded;

	i = 0;
	result = ft_strdup("");
	while (str && str[i])
	{
		if (str[i] == '$' && str[i + 1] && (ft_isalnum(str[i + 1])
				|| str[i + 1] == '_' || str[i + 1] == '?' || str[i + 1] == '$'))
		{
			j = i;
			while (str[j] && (ft_isalnum(str[j + 1]) || str[j + 1] == '_'
					|| str[j + 1] == '?'))
				j++;
			token = ft_substr(str, i, j - i + 1);
			k = 0;
			expanded = replace_by_var(ft_strdup(token), &k, prompt);
			result = ft_strjoin_free(result, expanded);
			free(token);
			i = j + 1;
		}
		else
		{
			result = ft_charjoin(result, str[i]);
			i++;
		}
	}
	return (result);
}

char	*ft_remove_quotes(char *str)
{
	char	*res;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!str)
		return (NULL);
	res = malloc(ft_strlen(str) + 1);
	if (!res)
		return (NULL);
	while (str[i])
	{
		if (str[i] != '\'' && str[i] != '"')
			res[j++] = str[i];
		i++;
	}
	res[j] = '\0';
	return (res);
}
