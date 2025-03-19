/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 11:46:16 by edaubert          #+#    #+#             */
/*   Updated: 2025/01/09 11:17:17 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	**ft_free(char **ptr, int i)
{
	while (i > 0)
		free(ptr[--i]);
	free(ptr);
	ptr = NULL;
	return (ptr);
}

static int	ft_count_word(char const *s1, char c)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (s1[i])
	{
		if (s1[i] != c && (i == 0 || s1[i - 1] == c))
			count++;
		i++;
	}
	return (count);
}

static int	ft_check_len(char const *s1, char c, int i)
{
	int	count;

	count = 0;
	while (s1[i])
	{
		if (s1[i] != c)
		{
			count++;
			i++;
		}
		else
			break ;
	}
	return (count);
}

static char	*ft_putword(const char *s, int len, int start)
{
	int		i;
	char	*tab;

	i = 0;
	tab = malloc((len + 1) * sizeof(char));
	if (!tab)
		return (NULL);
	while (i < len)
	{
		tab[i] = s[start];
		start++;
		i++;
	}
	tab[i] = '\0';
	return (tab);
}

char	**ft_split(char const *s, char c)
{
	int		i;
	int		n;
	char	**tab;

	i = 0;
	n = 0;
	if (!s)
		return (NULL);
	tab = malloc((ft_count_word(s, c) + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	while (n < ft_count_word(s, c))
	{
		while (s[i] && s[i] == c)
			i++;
		tab[n] = ft_putword(s, ft_check_len(s, c, i), i);
		if (!tab[n])
			return (ft_free(tab, n));
		i += ft_check_len(s, c, i);
		n++;
	}
	tab[n] = NULL;
	return (tab);
}
/*
int	main()
{
	char const	tab[] = "   Bonjour ca va tu vas bien ?";
	char const	c = ' ';
	char	**newtab;
	int	i = 0;
	int j = 0;

	printf("Nombre d'elements : %d\n", ft_count_word(tab, c));
	while (tab[i])
	{
		if (ft_check_len(tab, c, i)
			&& ft_check_len(tab, c, i) > ft_check_len(tab, c, i - 1))
		{	
			printf("taille element %d : %d\n", j, ft_check_len(tab, c, i));
			j++;
		}
		i++;
	}
	i = 0;
	j = 0;
	printf("\n");
	newtab = ft_split(tab, c);
	while (i <= ft_count_word(tab, c))
	{
		printf("element %d : %s\n", i, newtab[i]);
		i++;
	}
}
*/
