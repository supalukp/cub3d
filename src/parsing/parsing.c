/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/08 16:40:19 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <unistd.h> //write et FILENO
#include <stdbool.h> //boolean
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <stdio.h> //perror
#include <stdlib.h> //free

static bool	open_cub_file(int *fd, char *cub)
{
	*fd = open(cub, O_RDONLY);
	if (*fd == -1)
	{
		perror("Error: .cub file failed to open");
		return (1);
	}
	return (0);
}

static bool	get_nb_lines(int fd, size_t *nb_lines)
{
	char	*line;

	*nb_lines = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		(*nb_lines)++;
		free(line);
	}
	return (0);
}

static bool	alloc_array(size_t nb_lines, char ***array)
{
	*array = malloc(sizeof(char *) * (nb_lines + 1));
	if (!*array)
	{
		perror("Error: malloc");
		return (1);
	}
	(*array)[nb_lines] = NULL;
	return (0);
}

static bool	fill_array(t_map *map, int fd)
{
	size_t	i;

	i = 0;
	while (i < map->line)
	{
		(map->array)[i] = get_next_line(fd);
		if (!(map->array)[i])
			break ;
		if (i == 0)
			map->col = ft_strlen((map->array)[i]);
		else
		{
			if (ft_strlen((map->array)[i]) != map->col)
				return (1);
		}
		i++;
	}
	(map->array)[map->line] = NULL;
	return (0);
}

static bool	get_map(t_data *data, int fd, char *cub)
{
	if (open_cub_file(&fd, cub) == 1)
		return (1);
	if (get_nb_lines(fd, &data->map.line) == 1)
		return (1);
	close(fd);
	if (open_cub_file(&fd, cub) == 1)
		return (1);
	if (alloc_array(data->map.line, &data->map.array) == 1)
	{
		close(fd);
		return (1);
	}
	fill_array(&data->map, fd);
	close(fd);
	return (0);
}

int	parser(int argc, char **argv)
{
	t_data data;
	int	fd;

	fd = -1;
	if (argc <= 1)
	{
		write(STDERR_FILENO, "Error: missing .cub file\n", 25);
		return (1);
	}
	if (get_map(&data, fd, argv[1]) == 1)
		return (1);
	display_array(data.map.array);
	clean_array(data.map.array);
	return (0);
}
