/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 16:37:05 by edaubert          #+#    #+#             */
/*   Updated: 2025/01/09 11:17:55 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *str, int c)
{
	int	len;

	if (c > 255)
		c = c % 256;
	len = ft_strlen(str);
	while (len >= 0)
	{
		if (str[len] == c)
			return ((char *)&str[len]);
		if (len == 0 && str[len] != c)
			return (0);
		len--;
	}
	return (0);
}

/*
int	main()
{
	const char	tab[] = "tripouille";

	printf("MA FONCTION : %s\n", ft_strrchr(tab, ' '));
	printf("la fonction : %s\n", strrchr(tab, ' '));
}
*/