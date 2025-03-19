/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 12:40:21 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/19 16:27:01 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <bsd/string.h>

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	min;
	size_t	i;
	size_t	len;

	if (size == 0)
		return (ft_strlen(src));
	len = ft_strlen(dest);
	if (size > len)
		min = len;
	else
		min = size;
	i = 0;
	while (src[i] && len + i < size - 1)
	{
		dest[len + i] = src[i];
		i++;
	}
	dest[len + i] = '\0';
	return (ft_strlen(src) + min);
}

/*
int	main()
{
	char	dest[] = "gr";
	char	src[] = "fdfd";
	char	dest1[] = "gr";
	char	src1[] = "fdfd";

	printf("Retour de la fonction : %zu\n", strlcat(dest, src, 0));
	printf("Source apres : %s\n", src);
	printf("Destination apres : %s\n\n", dest);
	printf("Retour de MA fonction : %zu\n", ft_strlcat(dest, src1, 0));
	printf("Source apres : %s\n", src1);
	printf("Destination apres : %s\n", dest1);
}
*/