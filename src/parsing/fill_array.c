/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_array.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:18:56 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/28 18:01:51 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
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

static bool	get_map_size(int fd, int *width, int *height, int start)
{
	char	*line;

	*height = -1;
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
	close(fd);
	(*width)--;
	if (*height < 2 || *width < 2)
	{
		if (*height < 0 || *width < 0)
			return (display_map_error(NULL, NO_MAP));
		return (display_map_error(NULL, MAP_TOO_SMALL));
	}
	return (SUCCESS);
}

static bool	alloc_array(int height, int width, char ***array)
{
	int	i;

	i = -1;
	*array = malloc(sizeof(char *) * (height + 2));
	if (!*array)
	{
		perror("Error: malloc");
		return (ERROR);
	}
	while (++i <= height)
	{
		(*array)[i] = malloc(sizeof(char) * (width + 2));
		if (!(*array)[i])
		{
			perror("Error: malloc");
			while (--i >= 0)
				free((*array)[i]);
			free(*array);
			return (ERROR);
		}
		ft_memset((*array)[i], ' ', width + 1);
		(*array)[i][width + 1] = '\0';
	}
	(*array)[height + 1] = NULL;
	return (SUCCESS);
}

static bool	fill_array_lines(t_map *map, int fd, int i, int *start)
{
	int		j;
	int		bytes;
	char	c;

	j = 0;
	while (j <= map->x + 1)
	{
		bytes = read(fd, &c, 1);
		if (bytes <= 0)
			break ;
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
		if (c == '\n')
			break ;
		map->array[i][j] = c;
		j++;
	}
	return (SUCCESS);
}

bool	fill_array(t_data *data, int fd, char *cub, int start)
{
	int	i;

	if (get_map_size(fd, &data->map.x, &data->map.y, start) == ERROR)
		return (ERROR);
	if (open_cub_file(&fd, cub) == ERROR)
		return (ERROR);
	if (alloc_array(data->map.y, data->map.x, &data->map.array) == ERROR)
	{
		close(fd);
		return (ERROR);
	}
	i = 0;
	while (i < data->map.y + 1)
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
