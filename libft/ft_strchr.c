/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 19:39:39 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/10 18:28:53 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *str, int c)
{
	size_t	i;

	i = 0;
	if (!str)
		return (NULL);
	if (c > 255)
		c = c % 256;
	while (str[i])
	{
		if (str[i] == c)
			return ((char *)&str[i]);
		i++;
	}
	if (str[i] == c)
		return ((char *)&str[i]);
	return (NULL);
}

/*
int	main()
{
	const char	tab[] = "tralalala";

	printf("MA FONCTION : %s\n", ft_strchr(tab, 't' + 256));
	printf("la fonction : %s\n", strchr(tab, 't' + 256));
}
*/