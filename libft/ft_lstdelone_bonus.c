/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 15:45:06 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 16:34:06 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void*))
{
	if (!lst || !del)
		return ;
	del(lst->content);
	free(lst);
}

/*
void	ft_del(void *content)
{
	free(content);
}

int	main()
{
	t_list	*elem = ft_lstnew("LAST"));
	t_list	*elem1 = ft_lstnew("P1"));
	t_list	*elem2 = ft_lstnew("P2"));
	t_list	*elem3 = ft_lstnew("P3"));

	elem1->next = elem2;
	elem2->next = elem3;
	elem3->next = elem;
	ft_lstdelone(elem2, ft_del);
	while (elem1)
	{
		printf("%s -> ", (char *)elem1->content);
		elem1 = elem1->next;
	}
}
*/