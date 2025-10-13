/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_errors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:37:56 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/13 20:17:15 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static void	get_xmax(char **map, size_t y, size_t *xmax)
{
	size_t	len;

	len = 0;
	while (map[y][len] && map[y][len] != '\n')
		len++;
	if (len - 1 > *xmax)
		*xmax = len - 1;
}

static bool	check_wall(char c)
{
	if (c == ' ')
		return (ERROR);
	return (SUCCESS);
}

// #include <stdio.h>
static bool	check_map_walls(t_map *m, size_t x, size_t y)
{
	char	**map;
	size_t	xmax;
	size_t	ymax;

	map = m->array;
	ymax = m->y;
	get_xmax(map, y, &m->x);
	xmax = m->x;
	// printf("x: %zu, xmax: %zu, y: %zu, ymax: %zu\n", x, xmax, y, ymax);
	if (y == 1)
		return (check_wall(map[y][x - 1]));//checker celui d'avant
	if (y < ymax)
		return (check_wall(map[y][x + 1]));//checker celui d'apres
	if (x == 1)
		return (check_wall(map[y - 1][x]));//checker celui du dessus
	if (map[y][x + 1] && x < xmax)
		return (check_wall(map[y + 1][x]));//checker celui du dessous
	return (SUCCESS);
}

static bool	display_map_error(char **map, int error)
{
	clean_array(map);
	if (error == WALL_ERROR)
		ft_printf("Error: map must be surrounded by walls\n");
	if (error == MAP_ERROR)
		ft_printf("Error: map can contain N, E, S, W, 1, 0, space\n");
	return (ERROR);
}

bool	check_map(t_map *m, size_t x, size_t y)
{
	char	**map;

	map = m->array;
	map[y][x] = '0'; //replace player pos by 0 in map
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '0')
			{
				if (check_map_walls(m, x, y) == ERROR)
					return (display_map_error(map, WALL_ERROR));
			}
			else if (map[y][x] != '1' && map[y][x] != ' '
				&& map[y][x] != '\n' && map[y][x] != '\0')
				// printf("c: %c\n", map[y][x]);
				return (display_map_error(map, MAP_ERROR));
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
