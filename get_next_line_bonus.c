/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amanet <amanet@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by amanet            #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by amanet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_read_loop(int fd, char *buffer, char *temp)
{
	char	*joined;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(buffer, '\n'))
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
		temp[bytes_read] = '\0';
		joined = ft_strjoin(buffer, temp);
		free(buffer);
		buffer = joined;
		if (!buffer)
			return (NULL);
	}
	return (buffer);
}

static char	*ft_read(int fd, char *buffer)
{
	char	*temp;

	if (ft_strchr(buffer, '\n'))
		return (buffer);
	temp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp)
	{
		free(buffer);
		return (NULL);
	}
	buffer = ft_read_loop(fd, buffer, temp);
	free(temp);
	return (buffer);
}

static char	*ft_split_line(char *buffer, char **res)
{
	size_t	j;
	size_t	rest_len;
	char	*temp;

	j = 0;
	while (buffer[j] != '\n')
		j++;
	j++;
	*res = malloc(sizeof(char) * (j + 1));
	if (!*res)
	{
		free(buffer);
		return (NULL);
	}
	ft_strlcpy(*res, buffer, j + 1);
	rest_len = ft_strlen(buffer + j);
	temp = malloc(sizeof(char) * (rest_len + 1));
	if (temp)
		ft_strlcpy(temp, buffer + j, rest_len + 1);
	free(buffer);
	return (temp);
}

static char	*ft_to_next_line(int fd, char *buffer, char **res)
{
	buffer = ft_read(fd, buffer);
	if (!buffer || buffer[0] == '\0')
	{
		free(buffer);
		*res = NULL;
		return (NULL);
	}
	if (ft_strchr(buffer, '\n'))
		return (ft_split_line(buffer, res));
	*res = buffer;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*buffer[FD_MAX];
	char		*res;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	if (!buffer[fd])
	{
		buffer[fd] = ft_calloc(1, sizeof(char));
		if (!buffer[fd])
			return (NULL);
	}
	res = NULL;
	buffer[fd] = ft_to_next_line(fd, buffer[fd], &res);
	return (res);
}
