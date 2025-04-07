/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 18:33:14 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 12:07:53 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/builtin_ed.h"

int	builtin_pwd(t_cmd *cmd)
{
	char	cwd[4096];

	if (cmd->args[1])
	{
		ft_putstr_fd("pwd: too many arguments\n", STDERR_FILENO);
		// g_status = 1;
		return (1);
	}
	if (getcwd(cwd, 4096))
	{
		ft_putstr_fd(cwd, STDOUT_FILENO);
		ft_putstr_fd("\n", STDOUT_FILENO);
		// g_status = 0;
		return (0);
	}
	else
	{
		ft_putstr_fd("minishell: pwd: \
			error retrieving current directory\n", STDERR_FILENO);
		// g_status = 1;
		return (1);
	}
}

// int	main(int ac, char **av)
// {
// 	t_cmd	*cmd = NULL;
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
// 	while (i < ac - 1)
// 		cmd->args[i++] = av[j++];
// 	cmd->args[i] = NULL;
// 	builtin_pwd(cmd);
// 	free(cmd->args);
// 	free(cmd);
// }