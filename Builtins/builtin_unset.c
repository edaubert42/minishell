/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 18:44:13 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/27 18:44:17 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	error_invalid_var(char *var, char *builtin, t_prompt *prompt)
{
	ft_putstr_fd(builtin, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(var, STDERR_FILENO);
	ft_putstr_fd(": not a valid identifier\n", STDERR_FILENO);
	prompt->exit_code = 1;
}

char	**delete_str(char **tab, char *to_delete)
{
	char	**new_tab;
	char	**tmp;
	char	*var;
	int		i;
	int		j;

	tmp = tab;
	var = ft_strjoin(to_delete, "=");
	i = 0;
	while (tab[i])
		i++;
	new_tab = malloc(i * sizeof(char *));
	if (!new_tab)
		return (free(var), NULL);
	i = -1;
	j = 0;
	while (tab[++i])
	{
		if (ft_strncmp(tab[i], var, ft_strlen(var)) != 0)
			new_tab[j++] = ft_strdup(tab[i]);
	}
	new_tab[j] = NULL;
	tab = new_tab;
	return (free(var), free_tab(tmp), tab);
}

int	var_is_valid(char *var)
{
	int	i;
	int	pos;

	if (!var)
		return (0);
	if (!ft_isalpha(var[0]) && var[0] != '_')
		return (0);
	pos = find_pos_equal(var);
	i = 0;
	while (i < pos)
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	builtin_unset(t_cmd *cmd, char ***env, t_prompt *prompt)
{
	int	i;
	int	invalid;

	invalid = 0;
	i = 1;
	while (cmd->args[i])
	{
		if (var_is_valid(cmd->args[i]) == 0 && !invalid)
		{
			error_invalid_var(cmd->args[i], "unset", prompt);
			invalid = 1;
		}
		else if (var_is_here(cmd->args[i], *env))
			*env = delete_str(*env, cmd->args[i]);
		i++;
	}
	prompt->exit_code = 0;
	return (0);
}
