/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amanet <amanet@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:42:53 by amanet            #+#    #+#             */
/*   Updated: 2026/12/11 15:22:38 by amanet           ###   ########.fr       */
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
	{
		if (read(fd, buffer, BUFFER_SIZE) == 0)
			return (NULL);
	}
	else if (!ft_strchr(buffer, '\n'))
	{
		temp = malloc(sizeof(char) * BUFFER_SIZE + 1);
		if (read(fd, temp, BUFFER_SIZE) == 0)
			return (NULL);
		// printf("\nDEBUG read %zd\n", read(fd, temp, BUFFER_SIZE));
		buffer = ft_strjoin(buffer, temp);
		// printf("\n DEBUG buffer [%s]\n", buffer);
		// printf("\n DEBUG temp [%s]\n", temp);
		free(temp);

	}
	// printf("\n DEBUG buffer [%s]\n", buffer);
	return (buffer);

}

char	*ft_to_next_line(int fd, char *buffer, char **res)
{
	int		j;
	char	*temp;

	j = 0;
	buffer = ft_read(fd, buffer);
	// printf("\n DEBUG buffer [%s]\n", buffer);
	if (buffer == NULL)
		*res = NULL;
	else if (ft_strchr(buffer, '\n'))
	{
		while (buffer[j] != '\n')
			j++;
		j++;
		ft_strlcpy(*res, buffer, j);
		temp = malloc(sizeof(char) * ft_strlen(buffer + j));
		ft_strlcpy(temp, buffer + j, ft_strlen(buffer + j) + 1);
		// printf("\n DEBUG buffer+j [%s]\n", buffer + j);
		// printf("\n DEBUG buffer [%s]\n", buffer);
		// printf("\n DEBUG temp [%s]\n", temp);
		free(buffer);
		buffer = malloc(sizeof(char) * ft_strlen(temp) + 1);
		ft_strlcpy(buffer, temp, ft_strlen(temp) + 1);
		free(temp);
		return (buffer);
	}
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char	*res;

	// printf("\n DEBUG buffer [%s]\n", buffer);
	res = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!res)
		return (NULL);
	if (!buffer)
	{
		buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
		if (!buffer)
			return (NULL);
	}
	buffer = ft_to_next_line(fd, buffer, &res);
	// printf("\n DEBUG res [%s]\n", res);
	if (res == NULL)
	{
		free(buffer);
		return (NULL);
	}
	return (res);
}


#include <fcntl.h>

int	main(void)
{
	int		fd;
	char	*nl;

	fd = open("get_next_line.h", O_RDONLY);
	if (fd == -1)
	{
		printf("\nError while opening file.\n");
		return (1);
	}
	nl = get_next_line(fd);
	printf("%s\n", nl);
	while (nl != NULL)
	{
		nl = get_next_line(fd);
		printf("%s\n", nl);
	}


	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	// printf("%s\n", get_next_line(fd));
	return (0);
}
