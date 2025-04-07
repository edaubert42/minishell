/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 10:28:34 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 19:33:41 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	builtin_echo(t_cmd *cmd)
{
	int	i;
	int	n_option;

	n_option = 0;
	i = 1;
	if (ft_strncmp(cmd->args[i], "-n", 2) == 0 && cmd->args[i][2] == '\0')
	{
		n_option = 1;
		i++;
	}
	while (cmd->args[i])
	{
		if (ft_strncmp(cmd->args[i], "$", 2) == 0)
			i++;
		if (cmd->args[i][0])
			ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
		if (cmd->args[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		i++;
	}
	if (!n_option)
		ft_putchar_fd('\n', STDOUT_FILENO);
	return (0);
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
// 	printf("arg 1 : %s\n", av[1]);
// 	while (i < ac - 1)
// 		cmd->args[i++] = av[j++];
// 	cmd->args[i] = NULL;
// 	builtin_echo(cmd);
// 	free(cmd->args);
// 	free(cmd);
// }