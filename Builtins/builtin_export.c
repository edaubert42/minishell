/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 11:38:13 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 00:36:00 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	find_pos_equal(char *str)
{
	int	pos;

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
	pos = 0;
	while (env[i])
	{
		pos = find_pos_equal(var);
		if (ft_strncmp(var, env[i], pos) == 0)
		{
			ft_strreplace(&env[i], var);
			break ;
		}
		i++;
	}
}

void	print_env_debug(char **env)
{
    int i = 0;
    printf("DEBUG: ENV dump:\n");
    while (env[i])
    {
        printf("  env[%d] = [%s]\n", i, env[i]);
        i++;
    }
}

void	add_var(char *var, char ***env_ptr)
{
    char    **new_env;
    char    **env;
    int     i;

    env = *env_ptr;
    printf("DEBUG: add_var() called with var = [%s]\n", var);
    print_env_debug(env);

    i = 0;
    while (env[i])
        i++;
    new_env = malloc((i + 2) * sizeof(char *));
    if (!new_env)
        return ;
    i = 0;
    while (env[i])
    {
        new_env[i] = ft_strdup(env[i]);
        i++;
    }
    new_env[i] = ft_strdup(var);
    new_env[i + 1] = NULL;
    free_tab(env);
    *env_ptr = new_env;

    printf("DEBUG: After add_var(), new env is:\n");
    print_env_debug(*env_ptr);
}

int	builtin_export(t_cmd *cmd, char ***env)
{
	int	i;

	printf("DEBUG: builtin_export called, cmd->args[0] = [%s]\n", cmd->args[0]);
    fflush(stdout);
	if (!cmd->args[1])
	{
		print_sorted_tab(*env);
		return (0);
	}
	i = 1;
	while (cmd->args[i])
	{
		// Si la variable n'est pas valide, on la saute
		if (!var_is_valid(cmd->args[i]))
		{
			// Optionnel : afficher une erreur pour variable invalide
			i++;
			continue;
		}
		if (var_is_here(cmd->args[i], *env) == 1)
			replace_var(cmd->args[i], *env);
		else
			add_var(cmd->args[i], env);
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
// 	builtin_export(cmd, &env);
// 	// i = 0;
// 	// while (env[i])
// 	// 	printf("%s\n", env[i++]);
// 	free(cmd->args);
// 	free(cmd);
// 	free_tab(env);
// }