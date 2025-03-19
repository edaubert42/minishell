/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:06:57 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/20 11:46:27 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count_numbers(int n)
{
	int	count;

	count = 0;
	if (n <= 0)
		count++;
	while (n != 0)
	{
		n = n / 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	int			count;
	char		*tab;
	long int	nb;

	nb = n;
	count = ft_count_numbers(n);
	tab = malloc((count + 1) * sizeof(char));
	if (!tab)
		return (NULL);
	tab[count] = '\0';
	if (nb == 0)
		tab[0] = '0';
	if (nb < 0)
	{
		tab[0] = '-';
		nb *= -1;
	}
	while (nb > 0 && --count >= 0)
	{
		tab[count] = nb % 10 + 48;
		nb = nb / 10;
	}
	return (tab);
}
/*
int	main()
{
	printf("nombre -2147483648 : %s\n", ft_itoa(-2147483648));
	printf("nombre -545 : %s\n", ft_itoa(-545));
	printf("nombre -5455456 : %s\n", ft_itoa(-5455456));
	printf("nombre 120 : %s\n", ft_itoa(120));
	printf("nombre 0 : %s\n", ft_itoa(0));
}
*/