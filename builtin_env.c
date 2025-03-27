/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 17:10:59 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/27 17:25:24 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/builtin.h"

int	builtin_env(char **env)
{
	int	i;

	if (!env || !env[0])
		return (0);
	i = 0;
	while (env[i])
		printf("%s\n", env[i++]);
	return (g_status = 0, 1);
}
