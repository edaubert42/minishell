/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:07:06 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:13:50 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// Ne fait rien ici car cmd->envp est un pointeur externe
void	builtin_unset(t_cmd *cmd)
{
	int		i = 1;

	while (cmd->args[i])
	{
		ft_putstr_fd("unset not yet implemented for envp\n", 2);
		i++;
	}
}
