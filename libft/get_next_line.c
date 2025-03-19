/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 13:38:24 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/10 18:32:41 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_init_line(char *line)
{
	line = malloc(1 * sizeof(char));
	if (!line)
		return (NULL);
	line[0] = '\0';
	return (line);
}

char	*ft_strjoin_gnl(char *line, char *buffer)
{
	int		i;
	int		j;
	char	*str;

	if (!line)
		line = ft_init_line(line);
	if (!line || !buffer)
		return (NULL);
	str = malloc(sizeof(char) * ((ft_strlen(line) + ft_strlen(buffer)) + 1));
	if (str == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (line[i])
	{
		str[i] = line[i];
		i++;
	}
	while (buffer[j])
		str[i++] = buffer[j++];
	str[ft_strlen(line) + ft_strlen(buffer)] = '\0';
	free(line);
	return (str);
}

char	*ft_get_char_nl(char *full_line)
{
	char	*char_nl;
	int		i;

	i = 0;
	if (!full_line || !*full_line || !ft_strchr(full_line, '\n'))
		return (NULL);
	while (full_line[i] != '\n' && full_line[i])
		i++;
	char_nl = ft_substr(full_line, i + 1, ft_strlen(full_line) - i);
	if (!*char_nl)
	{
		free(char_nl);
		char_nl = NULL;
	}
	full_line[i + 1] = '\0';
	return (char_nl);
}

char	*ft_get_line(int fd, char *first_char_nl)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(first_char_nl, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buffer);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		first_char_nl = ft_strjoin_gnl(first_char_nl, buffer);
	}
	free(buffer);
	return (first_char_nl);
}

char	*get_next_line(int fd)
{
	static char	*first_char_nl = NULL;
	char		*full_line;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE >= 2147483647)
		return (NULL);
	full_line = ft_get_line(fd, first_char_nl);
	if (!full_line || !*full_line)
	{
		free(full_line);
		free(first_char_nl);
		full_line = NULL;
		first_char_nl = NULL;
		return (NULL);
	}
	first_char_nl = ft_get_char_nl(full_line);
	return (full_line);
}

// int	main()
// {
// 	int	fd;
// 	char *gnl = NULL;
// 	int	i = 0;

// 	// fd = 0;
// 	fd = open("ft_putnbr_fd.c", O_RDONLY);
// 	if (fd < 0)
// 		return (0);
// 	while ((gnl = get_next_line(fd)) != NULL)
// 	{
// 		printf("[%d] : %s", i, gnl);
// 		i++;
// 		free(gnl);
// 	}
// 	close(fd);
// 	return (0);
// }
// 
// 
// int    main(void)
// {
//     char *line;
//     char *name = "read_error.txt";
//     int fd = open(name, O_RDONLY);
//     line = get_next_line(fd);
//     printf("%s\n", line);
//     free(line);
//     line = get_next_line(fd);
//     printf("%s\n", line);
//     free(line);
//     line = get_next_line(10);
//     printf("%s\n", line);
//     free(line);
//     close(fd);
//     fd = open(name, O_RDONLY);
//     line = get_next_line(fd);
//     printf("%s\n", line);
//     free(line);
// 	close(fd);
//     fd = open(name, O_RDONLY);
//     line = get_next_line(fd);
//     printf("%s\n", line);
//     free(line);
// 	close(fd);
//     fd = open(name, O_RDONLY);
//     line = get_next_line(fd);
//     printf("%s\n", line);
//     free(line);
//     return (0);
// }
