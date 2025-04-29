/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/29 18:25:59 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	is_explicit_path(const char *name)
{
	return (name && ft_strchr(name, '/') != NULL);
}

void	handle_exec_error(const char *cmd_name)
{
	int	err;

	err = errno;
	report_error(cmd_name, NULL);
	if (err == ENOENT)
		_exit(127);
	if (err == EACCES || err == EISDIR)
		_exit(126);
	_exit(EXIT_FAILURE);
}

void	setup_redirections(t_cmd *cmd)
{
	int	fd;
	int	flags;

	if (cmd->infile.name)
	{
		fd = open(cmd->infile.name, O_RDONLY);
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	if (cmd->outfile.name)
	{
		if (cmd->append_mode)
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		fd = open(cmd->outfile.name, flags, 0644);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
}

int	check_explicit_path(const char *path, const char *name, t_prompt *prompt)
{
	struct stat	st;

	if (stat(path, &st) < 0)
	{
		report_error(name, prompt);
		return (1);
	}
	if (S_ISDIR(st.st_mode))
	{
		errno = EISDIR;
		report_error(name, prompt);
		prompt->exit_code = 126;
		return (1);
	}
	if (access(path, X_OK) < 0)
	{
		report_error(name, prompt);
		prompt->exit_code = 126;
		return (1);
	}
	return (0);
}

int	check_directory_in_path(const char *path, \
			const char *name, t_prompt *prompt)
{
	struct stat	st;

	if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		report_cmd_not_found(name, prompt);
		return (1);
	}
	return (0);
}
