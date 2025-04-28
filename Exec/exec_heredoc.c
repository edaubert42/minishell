/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 22:16:59 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/27 19:37:38 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	create_heredoc(char *delimiter, char *filename, t_prompt *prompt)
{
	char	*line;
	int		fd;

	signal(SIGINT, handle_signal);
	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (1);
	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
			break ;
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		line = handle_var_heredoc(line, prompt);
		ft_putendl_fd(line, fd);
		free(line);
		if (g_signal == SIGINT)
			prompt->heredoc_interrupted = 0;
	}
	if (close(fd) == -1)
		perror("Error: close heredoc");
	signal(SIGINT, SIG_IGN);
	return (0);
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
