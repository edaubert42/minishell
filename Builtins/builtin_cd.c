/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 11:34:00 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/28 13:02:36 by edaubert         ###   ########.fr       */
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

int	builtin_cd(t_cmd *cmd, char **env, t_prompt *prompt)
{
	char	*path;

	if (!cmd->args[1])
	{
		path = getenv("HOME");
		if (!path)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (prompt->exit_code = 1);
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
