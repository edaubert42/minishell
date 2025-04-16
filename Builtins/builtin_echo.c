/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 10:28:34 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/16 13:49:22 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// void	putstr_avoid_quotes(char *str)
// {
// 	int	quote;
// 	int	i;

// 	quote = 0;
// 	i = 0;
// 	while (str[i])
// 	{
// 		if ((str[i] == '"' || str[i] == '\'') && !quote)
// 			quote = str[i++];
// 		else if (str[i] == quote)
// 		{	
// 			quote = 0;
// 			i++;
// 		}
// 		else 
// 			ft_putchar_fd(str[i++], STDOUT_FILENO);
// 	}
// }

int	builtin_echo(t_cmd *cmd)
{
	int	i;
	int	n_option;

	n_option = 0;
	i = 1;
	if (cmd->args[i] && ft_strncmp(cmd->args[i], "-n", 3) == 0)
	{
		n_option = 1;
		i++;
	}
	while (cmd->args[i])
	{
		if (cmd->args[i])
			ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
			// putstr_avoid_quotes(cmd->args[i]);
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