/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/27 20:29:48 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

static int	is_explicit_path(const char *name);
static void	setup_redirections(t_cmd *cmd);
static int	check_explicit_path(const char *path, const char *name, t_prompt *prompt);
static int	check_directory_in_path(const char *path, const char *name, t_prompt *prompt);

static int	is_explicit_path(const char *name)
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

static void	setup_redirections(t_cmd *cmd)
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

static int	check_explicit_path(const char *path, const char *name, t_prompt *prompt)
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

static int	check_directory_in_path(const char *path, const char *name, t_prompt *prompt)
{
	struct stat	st;

	if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		report_cmd_not_found(name, prompt);
		return (1);
	}
	return (0);
}

void	exec_external(t_cmd *cmd, t_prompt *prompt)
{
	char	*name;
	char	*path;
	pid_t	pid;
	int		status;

	if (!cmd->args || !(name = cmd->args[0]) || name[0] == '\0')
	{
		prompt->exit_code = 0;
		return ;
	}
	if (is_explicit_path(name))
		path = name;
	else if (cmd->final_path)
		path = cmd->final_path;
	else
	{
		report_cmd_not_found(name, prompt);
		return ;
	}
	if (is_explicit_path(name))
	{
		if (check_explicit_path(path, name, prompt))
			return ;
	}
	else
	{
		if (check_directory_in_path(path, name, prompt))
			return ;
	}
	if_not_int((pid = fork()) != -1, "fork", prompt);
	if (pid == 0)
	{
		setup_redirections(cmd);
		execve(path, cmd->args, prompt->env);
		handle_exec_error(name);
	}
	else
	{
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
			prompt->exit_code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			prompt->exit_code = 128 + WTERMSIG(status);
	}
}
