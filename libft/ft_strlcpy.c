/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 11:43:41 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/19 13:44:36 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while (i < (size - 1) && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (ft_strlen(src));
}

/*
int	main()
{
	char	dest[2];
	char	src[] = "Hello, tout le monde";
	
	printf("Destination avant : %s\n", dest);
	//printf("Retour de la fonction : %zu\n", strlcpy(dest, src, 0));
	printf("Retour de MA fonction : %zu\n", ft_strlcpy(dest, src, 0));
	printf("Source apres : %s\n", src);
	printf("Destination apres : %s\n", dest);	
}
*/