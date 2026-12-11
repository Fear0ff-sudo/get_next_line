/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amanet <amanet@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:42:53 by amanet            #+#    #+#             */
/*   Updated: 2026/12/11 12:55:42 by amanet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

#include "get_next_line.h"
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

char	*ft_read(int fd, char *buffer)
{
	char	*temp;

	if (!buffer)
		read(fd, buffer, BUFFER_SIZE);
	else if (!ft_strchr(buffer, '\n'))
	{
		temp = malloc(sizeof(char) * BUFFER_SIZE + 1);
		read(fd, temp, BUFFER_SIZE);
		buffer = ft_strjoin(buffer, temp);
		free(temp);
	}
	return (buffer);
	// printf("\n DEBUG buffer%s\n", buffer);
}

char	*ft_to_next_line(int fd, char *buffer, char *res)
{
	// int		i;
	int		j;
	char	*temp;

	j = 0;
	buffer = ft_read(fd, buffer);
	if (ft_strchr(buffer, '\n'))
	{
		while (buffer[j] != '\n')
			j++;
		ft_strlcpy(res, buffer, j);
		temp = malloc(sizeof(char) * (ft_strlen(buffer + j) - j) + 1);
		ft_strlcpy(temp, buffer + j, ft_strlen(buffer + j) - j);
		free(buffer);
		buffer = malloc(sizeof(char) * ft_strlen(temp) + 1);
		ft_strlcpy(buffer, temp, ft_strlen(temp));
		free(temp);
		return (res);
	}
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char	*res;

	res = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!res)
		return (NULL);
	if (!buffer)
	{
		buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
		if (!buffer)
			return (NULL);
	}
	ft_to_next_line(fd, buffer, res);
	return (res);
}


#include <fcntl.h>

int	main(void)
{
	int	fd;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("\nError while opening file.\n");
		return (1);
	}
	printf("%s\n", get_next_line(fd));
	printf("%s\n", get_next_line(fd));
	return (0);
}
