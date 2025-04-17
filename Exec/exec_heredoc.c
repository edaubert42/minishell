/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 22:16:59 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/17 23:27:12 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_heredoc_index = 0;

int	create_heredoc(char *delimiter, char *filename)
{
	char	*line;
	int		fd;

	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (1);

	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
			break;
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break;
		}
		ft_putendl_fd(line, fd);
		free(line);
	}
	if (close(fd) == -1)
		perror("Error: close heredoc");

	return (0);
}

char	*generate_heredoc_name(void)
{
	char	*index_str;
	char	*filename;

	index_str = ft_itoa(g_heredoc_index++);
	filename = ft_strjoin(".heredoc_", index_str);
	free(index_str);
	return (filename);
}
