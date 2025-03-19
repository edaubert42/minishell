/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 12:31:03 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/19 18:26:33 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	full_size;

	full_size = nmemb * size;
	if (nmemb != 0 && (full_size / nmemb != size))
		return (NULL);
	ptr = malloc(full_size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, full_size);
	return (ptr);
}

/*
int	main()
{
	int	tab[] = {1, 2, 3, 5, 8};
	char	tab1[5] = "HENRY";
	int	*tabint;
	char	*tabchar;
	int	i;

	tabint = tab;
	i = 0;
	while (i < 5)
	{	
		printf("AVANT tab[%d] = %d\n", i, tabint[i]);
		i++;
	}
	printf("\n");
	tabint = ft_calloc(6, sizeof(int));
	i = 0;
	while (i < 6)
	{	
		printf("APRES tab[%d] = %d\n", i, tabint[i]);
		i++;
	}
	printf("\n");
	tabchar = tab1;
	i = 0;
	while (i < 5)
	{	
		printf("AVANT tab[%d] = %c\n", i, tabchar[i]);
		i++;
	}
	printf("\n");
	tabchar = ft_calloc(3, sizeof(char *));
	i = 0;
	while (i < 5)
	{	
		printf("APRES tab[%d] = %c\n", i, tabchar[i]);
		i++;
	}
}
*/