/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 10:31:31 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 14:46:42 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	error_invalid_var(char *var)
{
	ft_putstr_fd("unset: ", STDERR_FILENO);
	ft_putstr_fd(var, STDERR_FILENO);
	ft_putstr_fd(": invalid parameter name\n", STDERR_FILENO);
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

int	builtin_unset(t_cmd *cmd, char ***env)
{
	int	i;
	int	invalid;

	invalid = 0;
	i = 1;
	while (cmd->args[i])
	{
		if (var_is_valid(cmd->args[i]) == 0 && !invalid)
		{
			error_invalid_var(cmd->args[i]);
			invalid = 1;
		}
		else if (var_is_here(cmd->args[i], *env))
			*env = delete_str(*env, cmd->args[i]);
		i++;
	}
	return (0);
}

// void	init_args_with_av(t_cmd **cmd, char **av, int ac)
// {
// 	int	i;
// 	int	j;

// 	*cmd = malloc(1 * sizeof(t_cmd));
// 	if (!*cmd)
// 		return ;
// 	(*cmd)->input_file = NULL;
// 	(*cmd)->output_file = NULL;
// 	(*cmd)->heredoc_delim = NULL;
// 	(*cmd)->next = NULL;
// 	(*cmd)->args = malloc((ac) * sizeof(char *));
// 	(*cmd)->args[ac - 1] = NULL;
// 	i = 0;
// 	j = 1;
// 	while (i < ac - 1)
// 		(*cmd)->args[i++] = av[j++];
// 	(*cmd)->args[i] = NULL;
// }

// int	main(int ac, char **av, char **envp)
// {
// 	int	i = 0;
// 	char **env;
// 	t_cmd *cmd = NULL;

// 	if (ac < 1 || !av[0])
// 		return (1);
// 	init_args_with_av(&cmd, av, ac);
// 	while (cmd->args[i])
// 		printf("%s\n", cmd->args[i++]);
// 	env = dup_env(envp);
// 	printf("************************\n");
// 	printf("************************\n");
// 	// i = 0;
// 	// while (cmd->args[++i])
// 	// 	env = delete_str(env, cmd->args[i]);
// 	builtin_unset(cmd, &env);
// 	i = 0;
// 	while (env[i])
// 		printf("%s\n", env[i++]);
// 	free(cmd->args);
// 	free(cmd);
// 	free_tab(env);
// }