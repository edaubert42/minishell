/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 16:51:39 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 17:25:05 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!lst || !f)
		return ;
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
}
/*
void	ft_strlowcase(void *content)
{
	int	i;
	char *str;

	str = (char *)content;
	i = 0;
	while (str[i])
	{
		if (str[i] >= 65 && str[i] <= 90)
		{
			str[i] = str[i] + 32;
		}
		i++;
	}
}
int	main()
{
	t_list	*elem = ft_lstnew(strdup("EDOUARD"));
	t_list	*elem1 = ft_lstnew(strdup("TU"));
	t_list	*elem2 = ft_lstnew(strdup("VAS"));
	t_list	*elem3 = ft_lstnew(strdup("BIEN"));
	t_list	*lst;

	elem1->next = elem2;
	elem2->next = elem3;
	elem3->next = elem;
	elem->next = NULL;
	ft_lstiter(elem1, ft_strlowcase);
	while (elem1)
	{
		printf("%s -> ", (char *)elem1->content);
		elem1 = elem1->next;
	}
}
*/
