/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 15:31:59 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 18:22:20 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
	{
		lst = lst->next;
	}
	return (lst);
}
/*
int	main()
{
	t_list	*elem = ft_lstnew("LAST");
	t_list	*elem1 = ft_lstnew("P1");
	t_list	*elem2 = ft_lstnew("P2");
	t_list	*elem3 = ft_lstnew("P3");
	t_list	*last;

	elem1->next = elem2;
	elem2->next = elem3;
	elem3->next = elem;
	last = ft_lstlast(elem1);
	printf("dernier element : %s\n", (char *)last->content);
}
*/