/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 11:05:23 by edaubert          #+#    #+#             */
/*   Updated: 2024/11/21 13:52:37 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	return (new);
}
/*
int	main()
{
	t_list	*content1 = ft_lstnew("Hello");
	t_list	*content2 = ft_lstnew("tout");
	t_list	*content3 = ft_lstnew("le monde");
	t_list	*start = content1;

	content1->next = content2;
	content2->next = content3;

	printf("%s ", (char *)content1->content);
	printf("%s ", (char *)content2->content);
	printf("%s ", (char *)content3->content);
}
*/