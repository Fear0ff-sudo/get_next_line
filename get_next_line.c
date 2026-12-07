/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amanet <amanet@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:42:53 by amanet            #+#    #+#             */
/*   Updated: 2026/12/07 15:12:22 by amanet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

char	*get_next_line(int fd)
{
	char	*buffer;

	buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read(fd, buffer, BUFFER_SIZE);
	return (buffer);
}

#include <stdio.h>
#include <fcntl.h>

int	main(void)
{
	int	fd;

	fd = open("get_next_line.c", O_RDONLY);
	if (fd == -1)
	{
		printf("\nError while opening file.\n");
		return (1);
	}
	printf("%s", get_next_line(fd));
	return (0);
}
