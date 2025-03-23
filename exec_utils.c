/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/23 14:00:53 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

void	if_not_int(int status, t_cmd *cmd, char *msg)
{
	if (status == -1)
		exit_error(cmd, msg);
}

void	exit_error(t_cmd *cmd, char *msg)
{
	ft_putstr_fd(msg, 2);
	if (cmd && cmd->cmd_free == 0)
	{
		free_cmd(cmd);
		cmd->cmd_free = 1;
		free(cmd);
	}
	exit(EXIT_FAILURE);
}

void open_infile(t_file *f)
{
    f->fd = open(f->name, O_RDONLY);
    if_not_int(f->fd != -1, NULL, "Error: cannot open infile");
}

void open_outfile(t_file *f)
{
    f->fd = open(f->name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if_not_int(f->fd != -1, NULL, "Error: cannot open or create outfile");
}

void	close_file(t_file *f)
{
	if (f->fd > 0)
		close(f->fd);
}
