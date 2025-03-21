/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:12:50 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:48:12 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include "../libft/libft.h"

typedef struct s_path
{
	char	*raw;
	char	**paths;
	char	*full;
}	t_path;

typedef struct s_cmd
{
	char	*cmd_user;
	char	**args; // Recup du parsing
	char	*final_path;
	char	**envp;
	char	*input; // recup du parsing
	char	*output; // Recup du parsing
	t_path	path_info;
	int		cmd_free;
}	t_cmd;



// free.c
void	free_tab(char **tab);
void	free_cmd(t_cmd *cmd);

// path.c
void	get_path_from_env(t_cmd *cmd);
void	search_path(t_cmd *cmd);
void	concat_full_path(t_cmd *cmd, char *dir, char *arg);

// utils.c
void	if_not(void *ptr, t_cmd *cmd, char *msg);
void	exit_error(t_cmd *cmd, char *msg);

#endif
