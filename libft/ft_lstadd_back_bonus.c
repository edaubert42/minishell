/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 14:08:00 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 18:27:53 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*tmp;

	if (!new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	tmp = *lst;
	while (tmp->next)
	{
		tmp = tmp->next;
	}
	tmp->next = new;
}
/*
int	main()
{
	t_list	*elem = ft_lstnew("LAST");
	t_list	*elem1 = ft_lstnew("P1");
	t_list	*elem2 = ft_lstnew("P2");
	t_list	*elem3 = ft_lstnew("P3");
	t_list	*head;

	head = elem1;
	elem1->next = elem2;
	elem2->next = elem3;
	printf("nombre d'elements dans ma chaine AVANT : %d\n", ft_lstsize(elem1));
	ft_lstadd_back(&elem1, elem);
	printf("nombre d'elements dans ma chaine APRES : %d\n", ft_lstsize(elem1));
	while (head)
	{
		printf("%s -> ", (char *)head->content);
		head = head->next;
	}
}
*/