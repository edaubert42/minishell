/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_files.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 19:39:51 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/29 14:52:25 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	open_infile(t_file *f)
{
	if (f->fd > 0 && f->fd != STDIN_FILENO)
	{
		if (close(f->fd) == -1)
			exit_error(NULL, "Error: close old infile\n");
	}
	f->fd = open(f->name, O_RDONLY);
	if (f->fd < 0)
	{
		report_error(f->name, NULL);
		f->fd = -1;
	}
}

void	open_outfile(t_file *f, int append_mode)
{
	int	flags;

	if (f->fd > 0 && f->fd != STDOUT_FILENO)
	{
		if (close(f->fd) == -1)
			exit_error(NULL, "Error: close old outfile\n");
	}
	if (append_mode)
		flags = O_WRONLY | O_CREAT | O_APPEND;
	else
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	f->fd = open(f->name, flags, 0644);
	if (f->fd < 0)
	{
		report_error(f->name, NULL);
		f->fd = -1;
	}
}

void	close_file(t_file *f)
{
	if (!f)
		return ;
	if (f->fd >= 0 && f->fd != STDOUT_FILENO && f->fd != STDIN_FILENO)
	{
		if (close(f->fd) == -1)
			perror("Error: close failed");
		f->fd = -1;
	}
}
