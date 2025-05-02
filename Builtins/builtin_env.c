/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 18:44:38 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/05/02 09:48:34 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	var_is_here(char *var, char **env)
{
	int	i;
	int	pos;

	if (!var || !env)
		return (0);
	i = 0;
	pos = find_pos_equal(var);
	while (env[i])
	{
		if (ft_strncmp(var, env[i], pos) == 0
			&& (env[i][pos] == '=' || env[i][pos] == '\0'))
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

int	builtin_env(char **env, t_cmd *cmd)
{
	int	i;

	if (!env || !env[0])
		return (0);
	i = 0;
	while (env[i])
	{
		if (ft_strchr(env[i], '='))
			printf("%s\n", env[i]);
		i++;
	}
	cmd->exit_code = 0;
	return (1);
}
