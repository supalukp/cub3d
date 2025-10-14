/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_with_length_return.c                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 13:51:34 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/14 14:26:06 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static bool	old_buffer(t_buffer *buffer, size_t size)
{
	size_t	new_capacity;
	char	*realloc;

	if (buffer->capacity - buffer->length < size)
	{
		if (buffer->capacity * 2 - buffer->length < size)
			new_capacity = buffer->length + size;
		else
			new_capacity = buffer->capacity * 2;
		realloc = malloc(new_capacity);
		if (realloc == NULL)
			return (false);
		if (buffer->data)
			ft_memmove(realloc, buffer->data, buffer->length);
		free(buffer->data);
		buffer->data = realloc;
		buffer->capacity = new_capacity;
	}
	return (true);
}

static int	read_until_nl(const int fd, t_buffer *buffer, char **eol_pos)
{
	size_t	eol_start;
	ssize_t	read_count;

	eol_start = 0;
	read_count = BUFFER_SIZE;
	while (true)
	{
		*eol_pos = ft_memchr(buffer->data + eol_start, '\n',
				buffer->length - eol_start);
		if (*eol_pos != NULL || read_count != BUFFER_SIZE)
			break ;
		eol_start = buffer->length;
		if (!old_buffer(buffer, BUFFER_SIZE))
			return (-1);
		read_count = read(fd, buffer->data + buffer->length, BUFFER_SIZE);
		if (read_count == -1)
			break ;
		buffer->length += read_count;
	}
	return (read_count);
}

static int	get_line(t_buffer *buffer, const char *eol_pos, char **line)
{
	size_t	line_length;

	line_length = 0;
	if (eol_pos != NULL)
		line_length = eol_pos - buffer->data + 1;
	else if (buffer->length > 0)
		line_length = buffer->length;
	*line = ft_strndup(buffer->data, line_length);
	if (!*line)
		return (-1);
	buffer->length -= line_length;
	ft_memmove(buffer->data, buffer->data + line_length, buffer->length);
	return (line_length);
}

int	gnl_int(const int fd, char **line)
{
	static t_buffer	buffer;
	ssize_t			read_count;
	int				line_length;
	char			*eol_pos;

	*line = NULL;
	line_length = 0;
	read_count = read_until_nl(fd, &buffer, &eol_pos);
	if (read_count != -1 && buffer.length > 0)
		line_length = get_line(&buffer, eol_pos, line);
	if (read_count <= 0 || *line == NULL)
	{
		free(buffer.data);
		buffer.data = NULL;
		buffer.length = 0;
		buffer.capacity = 0;
		if (read_count == -1)
		{
			free(*line);
			*line = NULL;
			return (-1);
		}
	}
	return (line_length);
}
