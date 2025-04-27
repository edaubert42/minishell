/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/27 19:42:35 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

void	if_not_int(int status, const char *what, t_prompt *prompt)
{
	if (status < 0)
	{
		report_error(what, prompt);
		exit(EXIT_FAILURE);
	}
}

void	exit_error(t_cmd *cmd, char *msg)
{
	if (msg)
		ft_putstr_fd(msg, STDERR_FILENO);
	if (cmd && cmd->cmd_free == 0)
	{
		free_cmd(cmd);
		cmd->cmd_free = 1;
		free(cmd);
	}
	exit(EXIT_FAILURE);
}

int	report_error(const char *what, t_prompt *prompt)
{
	int	err;

	err = errno;
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd((char *)what, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putendl_fd(strerror(err), STDERR_FILENO);
	if (prompt)
	{
		if (err == EACCES)
			prompt->exit_code = 126;
		else if (err == ENOENT)
			prompt->exit_code = 127;
		else
			prompt->exit_code = err;
	}
	return (-1);
}

void	report_cmd_not_found(const char *cmd, t_prompt *prompt)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd((char *)cmd, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	if (prompt)
		prompt->exit_code = 127;
}
