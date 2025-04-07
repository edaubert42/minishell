/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:49:21 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "Builtins/builtin.h"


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
}

void execute_all(t_cmd **cmds)
{
	t_exec exec;

	exec.cmds = cmds;
	exec.cmd_count = cmd_len(cmds);

	if (exec.cmd_count == 1)
	{
		if (is_builtin(cmds[0]))
			exec_builtin(cmds[0]);
		else
			exec_external(cmds[0]);
	}
	else
	{
		exec.pipes = create_pipes(exec.cmd_count - 1);
		pipe_cmds(&exec);
		free_pipes(exec.pipes, exec.cmd_count - 1);
	}
}

int	exec(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;

	t_cmd **cmds = mock_cmds(argc, argv, envp); //Pour essai sans parsing()
	//t_cmd **cmds = parsing(argc, argv, envp);

	execute_all(cmds);
	free_all_cmds(cmds);

	return (0);
}

int main(int argc, char **argv, char **envp)
{
	return exec(argc, argv, envp); // ↪️ appel de ta fonction
}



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
