/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_expender_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 18:01:08 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/21 15:28:14 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/03/26 14:46:22 by edaubert         ###   ########.fr       */
>>>>>>> Edouard
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

char	*switch_content(char *token, int start, int end, char *value)
{
	char	*before_var;
	char	*after_var;
	char	*tmp;
	char	*full_token;

	before_var = ft_substr(token, 0, start);
	after_var = ft_substr(token, end + 1, ft_strlen(token));
	tmp = ft_strjoin(before_var, value);
	full_token = ft_strjoin(tmp, after_var);
	free(tmp);
	free(token);
	free(before_var);
	free(after_var);
	free(value);
	return (full_token);
}
