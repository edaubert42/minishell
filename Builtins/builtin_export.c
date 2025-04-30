/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 11:38:13 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/30 20:08:21 by edaubert         ###   ########.fr       */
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

	tmp = NULL;
	to_print = dup_env(env);
	i = -1;
	while (to_print[++i] && to_print[i + 1])
	{
		if (ft_strncmp(to_print[i], to_print[i + 1], 4096) > 0)
			ft_swap(tmp, to_print, &i);
	}
	i = -1;
	while (to_print[++i])
	{
		pos = find_pos_equal(to_print[i]);
		if (pos != ft_strlen(to_print[i]))
			printf("export %.*s=\"%s\"\n", pos,
				to_print[i], to_print[i] + pos + 1);
		else
			printf("export %s\n", to_print[i]);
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

	error = 0;
	if (!cmd->args[1])
		return (print_sorted_tab(*env), cmd->exit_code = 0);
	i = 0;
	while (cmd->args[++i] && prompt->cmd_count == 1)
	{
		if (cmd->args[i] && !var_is_valid(cmd->args[i]))
		{
			error_invalid_var(cmd->args[i], "export", prompt);
			error = 1;
			continue ;
		}
		if (cmd->args[i] && ft_strchr(cmd->args[i], '=')
			&& var_is_here(cmd->args[i], *env) == 1)
			replace_var(cmd->args[i], *env);
		else if (cmd->args[i])
			add_var(cmd->args[i], env);
	}
	if (error == 1)
		cmd->exit_code = 1;
	return (0);
}
