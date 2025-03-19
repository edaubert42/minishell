/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 18:29:13 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 18:19:46 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

/*
int	main()
{
	t_list	*elem1 = ft_lstnew("tout");
	t_list	*elem2 = ft_lstnew("le monde");
	t_list	*elem3 = ft_lstnew("Hello");
	t_list	*head;

	head = elem1;
	elem1->next = elem2;
	printf("AVANT AJOUT :\n");
	while (head)
	{
		printf("%s -> ", (char *)head->content);
		head = head->next;
	}
	printf("NULL\n");
	ft_lstadd_front(&elem1, elem3);
	printf("APRES AJOUT :\n");
	head = elem1;
	while (head)
	{
		printf("%s -> ", (char *)head->content);
		head = head->next;
	}
	printf("NULL\n");
}
*/