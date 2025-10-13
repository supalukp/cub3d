/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 17:42:45 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/13 16:07:02 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdio.h> //perror
#include <stdlib.h> //malloc et free

static bool	get_nb_columns(int fd, size_t *nb_columns)
{
	char	*line;

	*nb_columns = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (ft_strcmp(line, "\n") != 0)
			(*nb_columns)++;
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
	while (i < map->col)
	{
		(map->array)[i] = get_next_line(fd);
		if (!(map->array)[i])
		{
			map->col = i;
			break ;
		}
		if (ft_strcmp((map->array)[i], "\n") == SUCCESS)
		{
			free((map->array)[i]);
			if (i == 0)
				continue ;
			map->col = i;
			break ;
		}
		i++;
	}
	(map->array)[map->col] = NULL;
}

bool	parse_map(t_data *data, int fd, char *cub)
{
	if (get_nb_columns(fd, &data->map.col) == ERROR)
		return (ERROR);
	close(fd);
	if (open_cub_file(&fd, cub) == ERROR)
		return (ERROR);
	if (alloc_array(data->map.col, &data->map.array) == ERROR)
	{
		close(fd);
		return (ERROR);
	}
	fill_array(&data->map, fd);
	close(fd);
	if (parse_player_pos(data->map.array, data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
