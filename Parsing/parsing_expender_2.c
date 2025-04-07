/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 18:01:08 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 19:07:26 by edaubert         ###   ########.fr       */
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
	after_var = ft_substr(token, end, ft_strlen(token) - end);
	tmp = ft_strjoin(before_var, value);
	full_token = ft_strjoin(tmp, after_var);
	free(tmp);
	free(token);
	free(before_var);
	free(after_var);
	free(value);
	return (full_token);
}
