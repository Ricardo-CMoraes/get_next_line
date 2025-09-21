/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rida-cos <rida-cos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 12:54:48 by rida-cos          #+#    #+#             */
/*   Updated: 2025/09/20 18:58:24 by rida-cos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}

void	free_two(char **buf1, char **buf2)
{
	if (buf1 && *buf1)
	{
		free(*buf1);
		*buf1 = NULL;
	}
	if (buf2 && *buf2)
	{
		free(*buf2);
		*buf2 = NULL;
	}
}

char	*read_file(char *buffer, int fd)
{
	ssize_t	bytes;
	char	*temp_buf;
	char	*new_buf;

	bytes = 1;
	while (!ft_strchr(buffer, '\n') && bytes > 0)
	{
		temp_buf = malloc(BUFFER_SIZE + 1);
		if (!temp_buf)
			return (0);
		bytes = read(fd, temp_buf, BUFFER_SIZE);
		if (bytes < 0)
		{
			free_two(&temp_buf, &buffer);
			return (0);
		}
		temp_buf[bytes] = '\0';
		new_buf = ft_strjoin(buffer, temp_buf);
		free_two(&temp_buf, &buffer);
		buffer = new_buf;
		if (!buffer)
			return (0);
	}
	return (buffer);
}

char	*update_buffer(char *buffer, char **line)
{
	char	*next_line_pos;
	char	*new_buffer;

	if (!buffer || buffer[0] == '\0')
	{
		free(buffer);
		return (NULL);
	}
	next_line_pos = ft_strchr(buffer, '\n');
	if (!next_line_pos)
	{
		*line = ft_strdup(buffer);
		free(buffer);
		return (NULL);
	}
	*line = ft_substr(buffer, 0, next_line_pos - buffer + 1);
	if (ft_strlen(next_line_pos + 1) == 0)
	{
		free(buffer);
		return (NULL);
	}
	new_buffer = ft_strdup(next_line_pos + 1);
	free(buffer);
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	static char	*main_buf[MAX_FD];
	char		*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!main_buf[fd])
	{
		main_buf[fd] = ft_strdup("");
		if (!main_buf[fd])
			return (0);
	}
	main_buf[fd] = read_file(main_buf[fd], fd);
	if (!main_buf[fd])
		return (NULL);
	main_buf[fd] = update_buffer(main_buf[fd], &line);
	if (!main_buf[fd])
		main_buf[fd] = NULL;
	return (line);
}
