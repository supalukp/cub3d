/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_array.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:18:56 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/24 11:12:18 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"
#include <stdio.h> //perror
#include <stdlib.h> //malloc
#include <unistd.h> //read

static int	get_width(char *line, int *curr_width, int i)
{
	int	len;
	int	width;

	len = 0;
	while (line[len] && line[len] != '\n')
		len++;
	if (i > 0)
	{
		if (len > *curr_width)
			width = len;
		else
			width = *curr_width;
	}
	else
		width = len;
	return (width);
}

static int	get_map_size(int fd, int *width, int *height, int start)
{
	char	*line;

	*height = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (start > 0)
		{
			free(line);
			start--;
			continue ;
		}
		if (ft_strcmp(line, "\n") != 0)
		{
			(*height)++;
			*width = get_width(line, width, *height);
		}
		free(line);
	}
	if (check_error_map_size(fd, *height, *width) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

static int	alloc_map(int height, int width, char ***array)
{
	int	i;

	i = -1;
	*array = malloc(sizeof(char *) * (height + 1));
	if (!*array)
		return (display_err(MAP_ALLOC, "Malloc"));
	while (++i < height)
	{
		(*array)[i] = malloc(sizeof(char) * (width + 1));
		if (!(*array)[i])
		{
			while (--i >= 0)
				free((*array)[i]);
			free(*array);
			return (display_err(MAP_ALLOC, "Malloc"));
		}
		ft_memset((*array)[i], ' ', width);
		(*array)[i][width] = '\0';
	}
	(*array)[height] = NULL;
	return (SUCCESS);
}

static int	fill_array_lines(t_map *map, int fd, int i, int *start)
{
	int		j;
	char	c;

	j = 0;
	while (j <= map->width)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (display_map_error(map->array, READ_ERROR));
		if (*start > 0)
		{
			if (c == '\n')
				(*start)--;
			continue ;
		}
		if (i == 0 && c == '\n' && j == 0)
			continue ;
		if (i > 0 && c == '\n' && j == 0)
			return (display_map_error(map->array, NEWLINES_IN_MAP));
		if (c == '\n' || c == '\0')
			break ;
		map->array[i][j] = c;
		j++;
	}
	return (SUCCESS);
}

int	fill_array(t_data *data, int fd, char *cub, int start)
{
	int	i;

	if (get_map_size(fd, &data->map.width, &data->map.height, start) == ERROR)
		return (ERROR);
	if (open_cub_file(&fd, cub) == ERROR)
		return (ERROR);
	if (alloc_map(data->map.height, data->map.width, &data->map.array) == ERROR)
	{
		close(fd);
		return (ERROR);
	}
	i = 0;
	while (i < data->map.height)
	{
		if (fill_array_lines(&data->map, fd, i, &start) == ERROR)
		{
			close(fd);
			return (ERROR);
		}
		i++;
	}
	close(fd);
	return (SUCCESS);
}
