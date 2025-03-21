/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 11:24:12 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

void	exit_error(t_cmd *cmd, char *msg)
{
	ft_putstr_fd(msg, 2);
	free_cmd(cmd);
	free(cmd);
	exit(EXIT_FAILURE);
}
