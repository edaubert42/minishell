/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_free_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 15:33:44 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/29 16:33:47 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	try_free(void *data)
{
	if (data)
	{	
		free(data);
		data = NULL;
	}
}

void	delete_here_doc(void)
{
	struct dirent	*entry;
	DIR				*directory;

	directory = opendir(".");
	entry = readdir(directory);
	while (entry)
	{
		if (!ft_strncmp(entry->d_name, ".heredoc_", 9))
			unlink(entry->d_name);
		entry = readdir(directory);
	}
}
