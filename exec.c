/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 19:39:53 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/27 12:17:17 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Fonction de test principale
// - Initialise deux commandes : "cat" (lecture du Makefile) et "wc -l" (comptage de lignes)
// - Redirige la sortie de la 2e commande vers un fichier "file2.txt"
// - Les deux commandes sont chaînées via un pipe avec la fonction pipe_cmds
// - Nettoie ensuite la mémoire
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
