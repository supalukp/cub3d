/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_doors_errors.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 16:51:57 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/14 19:23:31 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

static int	check_multiple_doors(t_map *m, int x, int y)
{
	char	**map;

	map = m->array;
	if (is_closed_door(map[y][x - 1]) || is_opened_door(map[y][x - 1]))
		return (ERROR);
	if (is_closed_door(map[y][x + 1]) || is_opened_door(map[y][x + 1]))
		return (ERROR);
	if (is_closed_door(map[y - 1][x]) || is_opened_door(map[y - 1][x]))
		return (ERROR);
	if (is_closed_door(map[y + 1][x]) || is_opened_door(map[y + 1][x]))
		return (ERROR);
	return (SUCCESS);
}

static int	check_door(t_map *m, int x, int y)
{
	char	**map;

	map = m->array;
	if (is_wall(map[y][x - 1]) && is_wall(map[y][x + 1]))
	{
		if ((is_wall(map[y - 1][x]) || is_wall(map[y + 1][x])))
			return (display_map_error(m->array, BLOCKED_DOOR));
	}
	else if (is_wall(map[y - 1][x]) && is_wall(map[y + 1][x]))
	{
		if (is_wall(map[y][x - 1]) || is_wall(map[y][x + 1]))
			return (display_map_error(m->array, BLOCKED_DOOR));
	}
	else
		return (display_map_error(m->array, DOOR_WALLS_MISSING));
	return (SUCCESS);
}

int	check_door_walls(t_map *m, int x, int y, bool *door)
{
	// char	c;

	*door = true;
	// c = m->array[y][x];
	if (check_map_walls(m, x, y) == ERROR)
		return (display_map_error(m->array, DOOR_EDGE_ERROR));
	if (check_multiple_doors(m, x, y) == ERROR)
		return (display_map_error(m->array, MULTIPLE_DOORS));
	if (check_door(m, x, y) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
