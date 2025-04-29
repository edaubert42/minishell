/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:50:02 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/29 14:52:39 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	file_error(char *file, t_prompt *prompt)
{
	if (access(file, F_OK) == -1)
		ft_putstr_fd("minishell: no such file or directory: ", STDERR_FILENO);
	else
		ft_putstr_fd("minishell: permission denied: ", STDERR_FILENO);
	ft_putstr_fd(file, STDERR_FILENO);
	ft_putchar_fd('\n', STDERR_FILENO);
	prompt->exit_code = 1;
}
