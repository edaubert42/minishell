/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isnumber.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<< HEAD:libft/ft_isnumber.c
/*   Created: 2025/04/06 20:30:45 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/06 20:32:37 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
=======
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 15:44:36 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/exec.h"
>>>>>>> refs/remotes/origin/dev:utils.c

int	ft_isnumber(const char *str)
{
	int	i = 0;

	if (!str || !str[0])
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}
