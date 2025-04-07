/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:02:06 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 11:06:52 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// liste toutes les variables d’environnement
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
