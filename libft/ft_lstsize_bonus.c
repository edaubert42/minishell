/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 13:55:40 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 14:07:08 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int	count;

	count = 0;
	while (lst)
	{
		lst = lst->next;
		count++;
	}
	return (count);
}

/*
int	main()
{
	t_list	*elem1 = ft_lstnew("Bonjour");
	t_list	*elem2 = ft_lstnew("Au revoir");
	t_list	*elem3 = ft_lstnew("Byebye");
	t_list	*elem4 = ft_lstnew("Adios");

	elem1->next = elem2;
	elem2->next = elem3;
	printf("Nombre d'elements de ma liste : %d\n", ft_lstsize(elem1));
}
*/