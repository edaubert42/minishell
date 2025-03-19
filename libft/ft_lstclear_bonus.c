/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 16:36:25 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/22 16:16:52 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*elem;

	if (!lst || !del)
		return ;
	while (*lst)
	{
		elem = (*lst)->next;
		del((*lst)->content);
		free(*lst);
		*lst = elem;
	}
	*lst = NULL;
}
