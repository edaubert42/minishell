/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 18:33:14 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/27 19:02:48 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	builtin_pwd(t_prompt *prompt)
{
	char	cwd[4096];

	if (getcwd(cwd, 4096))
	{
		ft_putstr_fd(cwd, STDOUT_FILENO);
		ft_putstr_fd("\n", STDOUT_FILENO);
		prompt->exit_code = 0;
		return (0);
	}
	else
	{
		ft_putstr_fd("minishell: pwd: \
			error retrieving current directory\n", STDERR_FILENO);
		prompt->exit_code = 1;
		return (1);
	}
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
