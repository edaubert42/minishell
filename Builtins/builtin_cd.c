/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 11:34:00 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/23 16:52:32 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	error_too_many_arg(void)
{
	ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
	ft_putstr_fd(": too many arguments\n", STDERR_FILENO);
}

void	error_no_file_folder(char *path)
{
	ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
	ft_putstr_fd(path, STDERR_FILENO);
	ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
}

int	replace_pwd(char **env, char *cwd)
{
	int	i;

	i = -1;
	while (env[++i])
	{
		if (ft_strncmp(env[i], "PWD=", 4) == 0)
		{	
			free(env[i]);
			env[i] = ft_strjoin("PWD=", cwd);
			return (1);
		}
	}
	return (0);
}

int	replace_old_pwd(char **env, char *old_pwd)
{
	int	i;

	i = -1;
	while (env[++i])
	{
		if (ft_strncmp(env[i], "OLDPWD=", 7) == 0)
		{	
			free(env[i]);
			env[i] = ft_strjoin("OLDPWD=", old_pwd);
			return (1);
		}
	}
	return (0);
}

void	update_pwd(char **env)
{
	char	cwd[4096];
	char	*old_pwd;

	old_pwd = getenv("PWD");
	if (getcwd(cwd, 4096))
		replace_pwd(env, cwd);
	if (getenv("OLDPWD") && old_pwd)
		replace_old_pwd(env, old_pwd);
}

int	builtin_cd(t_cmd *cmd, char **env, t_prompt *prompt)
{
	char	*path;

	if (!cmd->args[1])
	{
		path = getenv("HOME");
		if (!path)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (1);
		}
	}
	else if (has_spaces(cmd->args[1]) || cmd->args[2])
	{	
		error_too_many_arg();
		return (prompt->exit_code = 1);
	}
	else
		path = cmd->args[1];
	if (chdir(path) == -1)
	{
		error_no_file_folder(path);
		return (prompt->exit_code = 1);
	}
	update_pwd(env);
	return (0);
}

// char	**dup_env(char **env)
// {
// 	char **new_env;
// 	int		i;
// 	int		count;

// 	count = 0;
// 	while(env[count])
// 		count++;
// 	new_env = malloc((count + 1) * sizeof(char *));
// 	i = -1;
// 	while (++i < count)
// 		new_env[i] = ft_strdup(env[i]);
// 	new_env[i] = NULL;
// 	return (new_env);
// }

// void	print_env(char **env)
// {
// 	int	i;

// 	i = 0;
// 	printf("***** ENVIRONMENT *****\n");
// 	while (env[i])
// 	{	
// 		if (ft_strncmp(env[i], "PWD=", 4) == 0)
// 			printf("%s\n", env[i]);
// 		if (ft_strncmp(env[i], "OLDPWD=", 7) == 0)
// 			printf("%s\n", env[i]);
// 		i++;
// 	}
// 	printf("************************\n");
// }

// void	print_cur_dir(void)
// {
// 	char	cwd[4096];

// 	if (getcwd(cwd, 4096))
// 		printf("Cur directory : %s\n", cwd);
// 	else
// 		printf("Cannot find cur directory...");
// }

// int	main(int ac, char **av, char **env)
// {
// 	t_cmd	*cmd = NULL;
// 	char	**env2;
// 	int		i;
// 	int		j;

// 	cmd = malloc(1 * sizeof(t_cmd));
// 	cmd->args = NULL;
// 	cmd->args = malloc((ac) * sizeof(char *));
// 	cmd->args[ac - 1] = NULL;
// 	i = 0;
// 	j = 1;
// 	if (ac < 2)
// 		return (1);
// 	printf("arg 1 : %s\n", av[1]);
// 	while (i < ac - 1)
// 		cmd->args[i++] = av[j++];
// 	cmd->args[i] = NULL;
// 	env2 = dup_env(env);
// 	builtin_cd(cmd, env2);
// 	print_env(env2);
// 	print_cur_dir();
// 	free(cmd->args);
// 	free(cmd);
// }