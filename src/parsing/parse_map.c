/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 17:42:45 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/14 18:27:26 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdio.h> //perror
#include <stdlib.h> //malloc et free

static int	get_width(char *line, int *curr_width, int i)
{
	int	len;
	int width;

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

static int	get_map_size(int fd, int *width)
{
	char	*line;
	int		height;

	height = -1;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (ft_strcmp(line, "\n") != 0)
		{
			height++;
			*width = get_width(line, width, height);
		}
		free(line);
	}
	if (height == -1)
		ft_printf("Error: map: nb of columns not found\n");
	return (height);
}

static bool	alloc_array(int nb_columns, int nb_lines, char ***array)
{
	int i;

	i = 0;
	*array = malloc(sizeof(char *) * (nb_columns + 2));
	if (!*array)
	{
		perror("Error: malloc");
		return (ERROR);
	}
	while (i <= nb_columns)
	{
		(*array)[i] = malloc(sizeof(char) * (nb_lines + 1));
		if (!(*array)[i])
		{
			perror("Error: malloc");
			while (--i >= 0)
				free((*array)[i]);
			free(*array);
			return (ERROR);
		}
		ft_memset((*array)[i], ' ', nb_lines);
		(*array)[i][nb_lines] = '\0';
		i++;
	}
	(*array)[nb_columns + 1] = NULL;
	return (SUCCESS);
}

// static bool	fill_array(t_map *map, int fd)
// {
// 	int	i;
// 	int	nb_lines;
// 	int bytes;

// 	i = 0;
// 	nb_lines = map->y + 1;
// 	while (i < nb_lines)
// 	{
// 		bytes = gnl_int(fd, &(map->array)[i]); //faire un tab fixe de la taille de x
// 		if (!(map->array)[i])
// 		{
// 			map->y = i;
// 			break ;
// 		}
// 		if (ft_strcmp((map->array)[i], "\n") == SUCCESS)
// 		{
// 			if (i == 0)
// 			{
// 				free((map->array)[i]);
// 				continue ;
// 			}
// 			map->y = i;
// 			clean_array(map->array);
// 			close (fd);
// 			return (ERROR);
// 		}
// 		i++;
// 	}
// 	(map->array)[nb_lines] = NULL;
// 	return (SUCCESS);
// }

bool	parse_map(t_data *data, int fd, char *cub)
{
	data->map.y = get_map_size(fd, &data->map.x);
	if (data->map.y == -1)
		return (ERROR);
	// ft_printf("map: x: %d, y: %d\n", data->map.x, data->map.y);
	close(fd);
	if (open_cub_file(&fd, cub) == ERROR)
		return (ERROR);
	if (alloc_array(data->map.y, data->map.x, &data->map.array) == ERROR)
	{
		close(fd);
		return (ERROR);
	}
	// if (fill_array(&data->map, fd) == ERROR)
	// 	return (ERROR);
	// close(fd);
	// if (parse_player_pos(data->map.array, data) == ERROR)
	// 	return (ERROR);
	// if (check_map(&data->map, data->p.x, data->p.y) == ERROR)
	// 	return (ERROR);
	return (SUCCESS);
}
