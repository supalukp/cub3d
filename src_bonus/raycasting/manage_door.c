/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_door.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 13:19:49 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/11 13:22:01 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

static void	change_door_tile(char ****map, int x, int y)
{
	if (is_closed_door((**map)[y][x]) == true)
		(**map)[y][x] = 'd';
	else if (is_opened_door((**map)[y][x]) == true)
		(**map)[y][x] = 'D';
}

static void	check_door_ahead(char ***map, int x, int y, double angle)
{
	
	if (angle >= SE && angle < SW)
		change_door_tile(&map, x, y + 1);
	else if (angle >= SW && angle < NW)
		change_door_tile(&map, x - 1, y);
	else if (angle >= NW && angle < NE)
		change_door_tile(&map, x, y - 1);
	else if (angle >= NE || angle < SE)
		change_door_tile(&map, x + 1, y);
}

void	manage_door(t_game *game)
{
	int	x;
	int	y;
	
	x = (int)(game->player.x / game->tile_size);
	y = (int)(game->player.y / game->tile_size);
	if (game->key_press_o == true)
	{
		check_door_ahead(&game->map, x, y, game->player.angle);
		game->key_press_o = false;
	}
}
