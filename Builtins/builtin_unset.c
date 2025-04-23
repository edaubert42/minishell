/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/04/23 16:54:31 by edaubert         ###   ########.fr       */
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

// char	**delete_str(char **tab, char *to_delete)
// {
// 	char	**new_tab;
// 	char	*pattern;
// 	int		count;
// 	int		i;
// 	int		j;

// 	// Crée un motif sous forme de "to_delete=" pour comparer
// 	pattern = ft_strjoin(to_delete, "=");
// 	if (!pattern)
// 		return (NULL);

// 	// Comptabilise le nombre d'entrées de l'ancien environnement
// 	count = 0;
// 	while (tab[count])
// 		count++;

// 	// Alloue le nouveau tableau avec count+1 emplacements (pour le NULL final)
// 	new_tab = malloc((count + 1) * sizeof(char *));
// 	if (!new_tab)
// 	{
// 		free(pattern);
// 		return (NULL);
// 	}

// 	j = 0;
// 	for (i = 0; tab[i]; i++)
// 	{
// 		// Si l'entrée ne commence pas par le motif "to_delete="
// 		if (ft_strncmp(tab[i], pattern, ft_strlen(pattern)) != 0)
// 		{
// 			new_tab[j] = ft_strdup(tab[i]);
// 			if (!new_tab[j])
// 			{
// 				// En cas d'échec, libère ce qui a été alloué
// 				while (j > 0)
// 				{
// 					j--;
// 					free(new_tab[j]);
// 				}
// 				free(new_tab);
// 				free(pattern);
// 				return (NULL);
// 			}
// 			j++;
// 		}
// 	}
// 	new_tab[j] = NULL;

// 	// Libère le motif et l'ancien tableau d'environnement
// 	free(pattern);
// 	free_tab(tab);  // Assure-toi que free_tab libère chaque élément et le tableau lui-même.

// 	return (new_tab);
// }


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

int var_is_valid(char *var)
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


// char	**delete_str(char **tab, char *to_delete)
// {
// 	char	**new_tab;
// 	char	**tmp;
// 	char	*var;
// 	int		i;
// 	int		j;

// 	tmp = tab;
// 	var = ft_strjoin(to_delete, "=");
// 	i = 0;
// 	while (tab[i])
// 		i++;
// 	new_tab = malloc(i * sizeof(char *));
// 	if (!new_tab)
// 		return (free(var), NULL);
// 	i = -1;
// 	j = 0;
// 	while (tab[++i])
// 	{
// 		if (ft_strncmp(tab[i], var, ft_strlen(var)) != 0)
// 			new_tab[j++] = ft_strdup(tab[i]);
// 	}
// 	new_tab[j] = NULL;
// 	tab = new_tab;
// 	return (free(var), free_tab(tmp), tab);
// }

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