/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 18:06:53 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/19 15:17:05 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <bsd/string.h>

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	len_little;

	if (!*little || little == big)
		return ((char *)big);
	if (len == 0)
		return (NULL);
	len_little = ft_strlen(little);
	while (*big && len >= len_little)
	{
		if (ft_strncmp(big, little, len_little) == 0)
			return ((char *)big);
		big++;
		len--;
	}
	return (NULL);
}

/*
int	main()
{
	const char	tab[] = "coucou";
	const char	tab1[] = "";
	const char	tab2[] = "coucou";
	const char	tab3[] = "";

	printf("MA FONCTION : %s\n", ft_strnstr(tab, tab1, 0));
	printf("la fonction : %s\n", strnstr(tab2, tab3, 0));
}
*/