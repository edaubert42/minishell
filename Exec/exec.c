/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/15 14:21:40 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

/*
// Test sans dépendre du parsing
t_cmd **mock_cmds(int argc, char **argv, char **envp)
{
	int		i = 1;
	int		j = 0;
	t_cmd	**cmds = malloc(sizeof(t_cmd *) * argc); // argc = nbr args + NULL

	if (!cmds)
		return (NULL);

	while (i < argc)
	{
		cmds[j] = init_cmd(argv[i], envp);
		i++;
		j++;
	}
	cmds[j] = NULL;
	return cmds;
}*/

void	execute(t_prompt *prompt)
{
	if (prompt->cmd_count == 1)
	{
		if (is_builtin(prompt->cmd))
			exec_builtin(prompt);
		else
			exec_external(prompt->cmd, prompt);
	}
	else if (prompt->cmd_count > 1)
	{
		prompt->pipes = create_pipes(prompt->cmd_count - 1);
		pipe_cmds(prompt);
		free_pipes(prompt->pipes, prompt->cmd_count - 1);
	}
}

// int	exec(t_prompt *prompt)
// {
// 	execute_all(prompt);
// 	free_all_cmds(&prompt->cmd);

// 	return (0);
// }

/*int main(int argc, char **argv, char **envp)
{
	return exec(argc, argv, envp); // ↪️ appel de ta fonction
}*/



/*
int main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	t_cmd *c1 = init_cmd("cat", envp);
	c1->infile.name = ft_strdup("Makefile");
	c1->outfile.name = NULL;
	t_cmd *c2 = init_cmd("wc -l", envp);
	c2->infile.name = NULL;
	c2->outfile.name = ft_strdup("file2.txt");
	pipe_cmds(c1, c2);
	free_cmd(c1);
	free(c1);
	free_cmd(c2);
	free(c2);
	return (0);
}
*/
