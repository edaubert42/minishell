/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:50:02 by jbensimo          #+#    #+#             */
/*   Updated: 2026/01/28 12:00:54 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	file_error(char *file, t_prompt *prompt)
{
	(void)prompt;
	if (access(file, F_OK) == -1)
		ft_putstr_fd("minishell: no such file or directory: ", STDERR_FILENO);
	else
		ft_putstr_fd("minishell: permission denied: ", STDERR_FILENO);
	ft_putstr_fd(file, STDERR_FILENO);
	ft_putchar_fd('\n', STDERR_FILENO);
}

void	close_all_fd(void)
{
	int	i;

	i = 3;
	while (i < 1024)
	{	
		close(i);
		i++;
	}
}
