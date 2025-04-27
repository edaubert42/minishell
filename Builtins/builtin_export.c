/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 11:38:13 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/27 18:41:54 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	find_pos_equal(char *str)
{
	int	pos;

	if (!str)
		return (0);
	pos = 0;
	while (str[pos] && str[pos] != '=')
		pos++;
	return (pos);
}

void	print_sorted_tab(char **env)
{
	char	*tmp;
	int		i;
	char	**to_print;
	int		pos;

	to_print = dup_env(env);
	i = -1;
	while (to_print[++i] && to_print[i + 1])
	{
		if (ft_strncmp(to_print[i], to_print[i + 1], 4096) > 0)
		{
			tmp = to_print[i];
			to_print[i] = to_print[i + 1];
			to_print[i + 1] = tmp;
			i = 0;
		}
	}
	i = -1;
	while (to_print[++i])
	{
		pos = find_pos_equal(to_print[i]);
		printf("export %.*s=\"%s\"\n", pos, to_print[i], to_print[i] + pos + 1);
	}
	free_tab(to_print);
}

void	replace_var(char *var, char **env)
{
	int		i;
	int		pos;

	i = 0;
	pos = find_pos_equal(var);
	while (env[i])
	{
		if (ft_strncmp(var, env[i], pos) == 0)
		{
			ft_strreplace(&env[i], var);
			break ;
		}
		i++;
	}
}

void	add_var(char *var, char ***env_ptr)
{
	char	**new_env;
	char	**env;
	int		i;

	env = *env_ptr;
	i = 0;
	while (env[i])
		i++;
	new_env = malloc((i + 2) * sizeof(char *));
	if (!new_env)
		return ;
	i = -1;
	while (env[++i])
		new_env[i] = ft_strdup(env[i]);
	new_env[i] = ft_strdup(var);
	new_env[i + 1] = NULL;
	free_tab(env);
	*env_ptr = new_env;
}

int	builtin_export(t_cmd *cmd, char ***env, t_prompt *prompt)
{
	int	i;
	int	error;

	if (!cmd->args[1])
	{
		print_sorted_tab(*env);
		return (prompt->exit_code = 0);
	}
	i = 0;
	while (cmd->args[++i])
	{
		if (!var_is_valid(cmd->args[i]))
		{
			error_invalid_var(cmd->args[i], "export", prompt);
			error = 1;
			continue ;
		}
		if (cmd->args[i] && var_is_here(cmd->args[i], *env) == 1)
			replace_var(cmd->args[i], *env);
		else if (cmd->args[i])
			add_var(cmd->args[i], env);
	}
	if (error == 1)
		prompt->exit_code = 1;
	return (0);
}
