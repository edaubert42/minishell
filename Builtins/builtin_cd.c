/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:00:28 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 11:06:04 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// change le répertoire courant
void	builtin_cd(t_cmd *cmd)
{
	const char	*path;

	// Si aucun argument → aller dans $HOME
	if (!cmd->args[1])
		path = getenv("HOME");
	else
		path = cmd->args[1];

	if (!path || chdir(path) == -1)
		perror("cd");
}
