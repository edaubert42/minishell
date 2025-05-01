/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/05/01 21:43:23 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

void	if_not_int(int status, const char *what, t_prompt *prompt, t_cmd *cmd)
{
	if (status < 0)
	{
		report_error(what, prompt, cmd);
		exit(EXIT_FAILURE);
	}
}

void	exit_error(t_cmd *cmd, char *msg)
{
	(void)cmd;
	if (msg)
		ft_putstr_fd(msg, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

int	report_error(const char *what, t_prompt *prompt, t_cmd *cmd)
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
			cmd->exit_code = 126;
		else if (err == ENOENT)
			cmd->exit_code = 127;
		else
			cmd->exit_code = err;
	}
	return (-1);
}

void	report_cmd_not_found(const char *cmd, t_prompt *prompt, t_cmd *cur_cmd)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd((char *)cmd, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	if (prompt)
		cur_cmd->exit_code = 127;
}

//dans exit_error apres putstr
	// if (cmd && cmd->cmd_free == 0)
	// {
	// 	cmd->cmd_free = 1;
	// 	free_cmd(cmd);
	// 	free(cmd);
	// }