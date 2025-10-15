/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_errors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:37:56 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/15 17:00:12 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static bool	check_wall(char c)
{
	if (c == ' ')
		return (ERROR);
	return (SUCCESS);
}

static bool	check_map_walls(t_map *m, int x, int y)
{
	char	**map;
	int		xmax;
	int		ymax;

	map = m->array;
	ymax = m->y;
	xmax = m->x;
	// ft_printf("x: %d, xmax: %d, y: %d, ymax: %d\n", x, xmax, y, ymax);
	if (y == 1)
		return (check_wall(map[y][x - 1]));//checker celui d'avant
	if (y < ymax)
		return (check_wall(map[y][x + 1]));//checker celui d'apres
	if (x == 1)
		return (check_wall(map[y - 1][x]));//checker celui du dessus
	if (map[y][x + 1] && x < xmax)
		return (check_wall(map[y + 1][x]));//checker celui du dessous
	//check les coins
	return (SUCCESS);
}

bool	check_map(t_map *m, int x, int y)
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
				// ft_printf("c: %c\n", map[y][x]);
				return (display_map_error(map, MAP_CHAR_ERROR));
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
