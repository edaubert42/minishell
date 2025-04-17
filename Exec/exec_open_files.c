/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_open_files.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 18:29:59 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/17 21:06:57 by YonathanetS      ###   ########.fr       */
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

int	try_open_input_files(t_cmd *cmd, t_prompt *prompt)
{
	t_cmd	*cur;
	int		i;

	cur = cmd;
	i = -1;

	printf("DEBUG: try_open_input_files for cmd = %s\n", cur->args ? cur->args[0] : "NULL");

	while (cur->input_file && cur->input_file[++i])
	{
		printf("  input_file[%d] = [%s]\n", i, cur->input_file[i]);

		cur->infile.fd = open(cur->input_file[i], O_RDONLY);
		if (cur->infile.fd == -1)
		{
			file_error(cur->input_file[i], prompt);
			return (1);
		}
		if (cur->input_file[i + 1])
			close(cur->infile.fd);
	}
	return (0);
}


int	open_right_mode(char *file, int append_mode)
{
	int	append_flags;
	int	trunc_flags;

	append_flags = O_WRONLY | O_CREAT | O_APPEND;
	trunc_flags = O_WRONLY | O_CREAT | O_TRUNC;

	if (append_mode)
		return (open(file, append_flags, 0644));
	else
		return (open(file, trunc_flags, 0644));
}

int	try_output_files(t_cmd *cmd, t_prompt *prompt)
{
	t_cmd	*cur;
	int		i;

	cur = cmd;
	i = -1;
	while (cur->output_file && cur->output_file[++i])
	{
		cur->outfile.fd = open_right_mode(cur->output_file[i], \
							cur->append_mode);
		if (cur->outfile.fd == -1)
		{
			file_error(cur->output_file[i], prompt);
			return (1);
		}
		if (cur->output_file[i + 1])
			close(cur->outfile.fd);
	}
	return (0);
}

void	open_files(t_prompt *prompt)
{
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{
		if (cur->first_file_type == 1)
			try_open_input_files(cur, prompt);
		else if (cur->first_file_type == 2)
			try_output_files(cur, prompt);
		cur = cur->next;
	}
}
