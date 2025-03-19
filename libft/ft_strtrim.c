/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 18:06:16 by edaubert          #+#    #+#             */
/*   Updated: 2025/01/09 11:18:19 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_check_set(char const c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static int	ft_check_length(char const *s1, char const *set)
{
	int	count;
	int	end;

	count = 0;
	while (*s1 && ft_check_set(*s1, set) == 1)
	{
		count++;
		s1++;
	}
	if (!*s1)
		return (count);
	end = ft_strlen(s1) - 1;
	while (end > 0 && ft_check_set(s1[end], set) == 1)
	{
		count++;
		end--;
	}
	return (count);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	i;
	size_t	j;
	size_t	len;
	char	*trimmed;

	if (!s1 || !set)
		return (NULL);
	len = ft_strlen(s1) - ft_check_length(s1, set);
	trimmed = malloc((len + 1) * sizeof(char));
	if (!trimmed)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i] && ft_check_set(s1[i], set) == 1)
		i++;
	while (j < len)
	{
		trimmed[j] = s1[i];
		j++;
		i++;
	}
	trimmed[j] = '\0';
	return (trimmed);
}

/*
int	main()
{
	const char	s[] = "--g-gg-TEST--gggg----";
	const char	set[] = "-";

	printf("%s\n", ft_strtrim(s, set));
}
*/