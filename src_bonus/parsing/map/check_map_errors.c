/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_errors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:37:56 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 17:42:59 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

int	check_error_map_size(int fd, int height, int width)
{
	close(fd);
	if (height < 3 || width < 3)
	{
		if (height == 0 || width == 0)
			return (display_map_error(NULL, NO_MAP));
		return (display_map_error(NULL, MAP_TOO_SMALL));
	}
	return (SUCCESS);
}

/**
 * @brief Checks if a position in the map has valid walls around it
 * 
 * This function verifies that all four neighboring positions (left, right, up,
 * down) of a given coordinate are not spaces (' '). This ensures that
 * walkable areas ('0') are properly enclosed by walls ('1') and not adjacent
 * to void spaces.
 * */
int	check_map_walls(t_map *m, int x, int y)
{
	char	**map;
	int		xmax;
	int		ymax;

	map = m->array;
	ymax = m->height - 1;
	xmax = m->width - 1;
	if (y == 0 || y >= ymax)
		return (ERROR);
	if (x == 0 || x >= xmax)
		return (ERROR);
	if (check_above_wall(map[y][x - 1]) == ERROR)
		return (ERROR);
	if (check_above_wall(map[y][x + 1]) == ERROR)
		return (ERROR);
	if (check_above_wall(map[y - 1][x]) == ERROR)
		return (ERROR);
	if (check_above_wall(map[y + 1][x]) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

/**
 * @brief Validates the entire map for cub3D game rules
 * 
 * This function performs comprehensive map validation by:
 * 1. Replacing the player position with '0' (walkable space)
 * 2. Checking that all walkable areas ('0') are surrounded by walls or other
 * valid characters
 * 3. Verifying that only valid characters exist in the map ('1', '0', ' ')*/
int	check_map(t_map *m, int x, int y, bool *door)
{
	char	**map;

	map = m->array;
	map[y][x] = '0';
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '0' && check_map_walls(m, x, y) == ERROR)
				return (display_map_error(map, WALL_ERROR));
			else if ((is_closed_door(map[y][x]) || is_opened_door(map[y][x]))
				&& check_door_walls(m, x, y, door) == ERROR)
				return (ERROR);
			else if (is_player(map[y][x]))
				return (display_map_error(map, MULTIPLE_PLAYER));
			else if (!is_map(map[y][x]) && !is_door(map[y][x]) 
				&& map[y][x] != '\n' && map[y][x] != '\0')
				return (display_map_error(map, MAP_CHAR_ERROR));
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
