/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 18:39:25 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/12 11:35:39 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest && !src)
		return (NULL);
	i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
	return (dest);
}

/*
int	main()
{
	char	dest[20];
	char	src[] = "Hello, tout le monde";
	
	printf("Destination avant : %s\n", dest);
	ft_memmove(dest, src, 5);
	printf("Source apres : %s\n", src);
	printf("Destination apres : %s\n", dest);	
}
*/