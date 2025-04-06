/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:02:06 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:13:58 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// Afficher toutes les variables d’environnement, ligne par ligne
void	builtin_env(t_cmd *cmd)
{
	int	i = 0;

	while (cmd->envp[i])
	{
		ft_putstr_fd(cmd->envp[i], 1);
		write(1, "\n", 1);
		i++;
	}
	(void)cmd;
}
