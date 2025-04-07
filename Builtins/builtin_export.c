/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:12:03 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 11:07:43 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

// ajoute/modifie une variable
void	builtin_export(t_cmd *cmd)
{
	int	i = 1;

	if (!cmd->args[1])
	{
		ft_putstr_fd("export: not implemented (display env sorted)\n", 2);
		return;
	}
	while (cmd->args[i])
	{
		ft_putstr_fd("export: not yet implemented: ", 2);
		ft_putstr_fd(cmd->args[i], 2);
		ft_putchar_fd('\n', 2);
		i++;
	}
}
