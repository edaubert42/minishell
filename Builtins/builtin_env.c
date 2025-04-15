/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 17:10:59 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 13:51:27 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	var_is_here(char *var, char **env)
{
	int	i;
	int	pos;

	i = 0;
	pos = 0;
	while (env[i])
	{
		pos = find_pos_equal(var);
		if (ft_strncmp(var, env[i], pos) == 0)
			return (1);
		i++;
	}
	return (0);
}

char	**dup_env(char **env)
{
	char	**new_env;
	int		i;
	int		count;

	count = 0;
	while (env[count])
		count++;
	new_env = malloc((count + 1) * sizeof(char *));
	if (!new_env)
		return (NULL);
	i = -1;
	while (++i < count)
		new_env[i] = ft_strdup(env[i]);
	new_env[i] = NULL;
	return (new_env);
}

int	builtin_env(char **env)
{
	int	i = 0;
	if (!env || !env[0])
		return (0);
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
	return (1);
}
