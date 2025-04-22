/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 22:16:59 by YonathanetS       #+#    #+#             */
/*   Updated: 2025/04/22 18:40:21 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*resolve_heredoc_delimiter(t_prompt *prompt, char *cur_value)
{
#if FORCE_HEREDOC_RAW
	if (prompt && prompt->cmd && prompt->cmd->args)
	{
		char **args = prompt->cmd->args;
		int count = 0;

		while (args[count])
			count++;

		if (count > 3)
		{
			printf("⚙️  HEREDOC override : [%s] ← [%s]\n", cur_value, args[3]);
			return ft_strdup(args[3]);  // on remplace par la valeur réellement tapée
		}
	}
#endif
	return ft_strdup(cur_value); // fallback par défaut
}


int	create_heredoc(char *delimiter, char *filename, t_prompt *prompt)
{
	char	*line;

	signal(SIGINT, handle_signal);// sigint_heredoc_handler);

	int	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (1);

	delimiter = resolve_heredoc_delimiter(prompt, delimiter);

	while (1 && prompt->heredoc_interrupted)
	{
		line = readline("heredoc> ");
		if (!line)
			break;

		// printf("DEBUG input = [%s], attendu = [%s]\n", line, delimiter);

		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break;
		}
		line = handle_var_heredoc(line, prompt),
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

	index_str = ft_itoa(prompt->heredoc_index++);  // ✅ on utilise ton champ struct
	filename = ft_strjoin(".heredoc_", index_str);
	free(index_str);
	return (filename);
}

