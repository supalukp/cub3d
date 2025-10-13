/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 17:42:45 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/13 16:57:37 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdio.h> //perror
#include <stdlib.h> //malloc et free

static bool	get_nb_columns(int fd, size_t *col)
{
	char	*line;

	*col = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (ft_strcmp(line, "\n") != 0)
			(*col)++;
		free(line);
	}
	return (SUCCESS);
}

static bool	alloc_array(size_t nb_columns, char ***array)
{
	*array = malloc(sizeof(char *) * (nb_columns + 1));
	if (!*array)
	{
		perror("Error: malloc");
		return (ERROR);
	}
	(*array)[nb_columns] = NULL;
	return (SUCCESS);
}

static void	fill_array(t_map *map, int fd)
{
	size_t	i;

	i = 0;
	while (i < map->y)
	{
		(map->array)[i] = get_next_line(fd);
		if (!(map->array)[i])
		{
			map->y = i;
			break ;
		}
		if (ft_strcmp((map->array)[i], "\n") == SUCCESS)
		{
			free((map->array)[i]);
			if (i == 0)
				continue ;
			map->y = i;
			break ;
		}
		i++;
	}
	(map->array)[map->y] = NULL;
}

static bool	check_map_errors(char **map, size_t x, size_t y)
{
	map[y][x] = '0'; //replace player pos by 0 in map
	//check if every zero is surrounded by 1 or 0
	return (0);
}

bool	parse_map(t_data *data, int fd, char *cub)
{
	if (get_nb_columns(fd, &data->map.y) == ERROR)
		return (ERROR);
	close(fd);
	if (open_cub_file(&fd, cub) == ERROR)
		return (ERROR);
	if (alloc_array(data->map.y, &data->map.array) == ERROR)
	{
		close(fd);
		return (ERROR);
	}
	fill_array(&data->map, fd);
	close(fd);
	if (parse_player_pos(data->map.array, data) == ERROR)
		return (ERROR);
	if (check_map_errors(data->map.array, data->p.x, data->p.y) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
