/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 22:16:59 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/05/02 11:29:37 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	setup_heredoc_signals(void)
{
	struct sigaction	sa;

	g_signal = 0;
	sa.sa_handler = sigint_heredoc_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGQUIT, &sa, NULL);
}

int	create_heredoc(char *delimiter, char *filename, t_prompt *prompt)
{
	char	*line;
	int		fd;

	setup_heredoc_signals();
	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (1);
	rl_catch_signals = 0;
	while (1)
	{
		if (g_signal == SIGINT)
			break ;
		line = readline("> ");
		if (!line)
			return (setup_interactive_signals(), close(fd), 1);
		if (ft_strcmp(line, delimiter) == 0 || g_signal == SIGINT)
		{
			free(line);
			line = NULL;
			break ;
		}
		line = handle_var_heredoc(line, prompt);
		ft_putendl_fd(line, fd);
		free(line);
	}
	setup_interactive_signals();
	return (close(fd), 0);
}

char	*generate_heredoc_name(t_prompt *prompt)
{
	char	*index_str;
	char	*filename;

	index_str = ft_itoa(prompt->heredoc_index++);
	filename = ft_strjoin(".heredoc_", index_str);
	free(index_str);
	return (filename);
}

void	start_heredoc(t_token *cur, t_cmd *cur_cmd, t_prompt *prompt)
{
	char	*tmp_name;
	char	*final_delim;
	int		hd_ret;

	cur_cmd->heredoc_delim = cur->value;
	tmp_name = generate_heredoc_name(prompt);
	final_delim = ft_strdup(cur_cmd->heredoc_delim);
	hd_ret = create_heredoc(final_delim, tmp_name, prompt);
	free(final_delim);
	if (hd_ret == 0)
	{
		cur_cmd->input_file = add_file_names(cur_cmd->input_file, tmp_name);
		cur_cmd->first_file_type = 1;
	}
	else
	{	
		g_signal = 0;
		prompt->heredoc_interrupted = 1;
		cur_cmd->exit_code = 130;
		prompt->exit_code = 130;
	}
	free(tmp_name);
}

// void	start_heredoc(t_token *cur, t_cmd *cur_cmd, t_prompt *prompt)
// {
// 	char	*tmp_name;
// 	char	*final_delim;
// 	int		hd_ret;

// 	cur_cmd->heredoc_delim = ft_strdup(cur->value);
// 	tmp_name = generate_heredoc_name(prompt);
// 	final_delim = NULL;
// 	final_delim = ft_strdup(cur_cmd->heredoc_delim);
// 	hd_ret = create_heredoc(final_delim, tmp_name, prompt);
// 	free(final_delim);
// 	if (hd_ret == 0)
// 		prompt->heredoc_interrupted = 0;
// 	ft_strreplace(&cur_cmd->heredoc_delim, cur->value);
// 	free(tmp_name);
// }
