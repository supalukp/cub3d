/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_door.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 13:19:49 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/17 13:20:46 by spunyapr         ###   ########.fr       */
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
	double	se;
	double	sw;
	double	nw;
	double	ne;

	se = (M_PI / 4);
	sw = (3 * (M_PI / 4));
	nw = (5 * (M_PI / 4));
	ne = (7 * (M_PI / 4));
	if (angle >= se && angle < sw)
		change_door_tile(&map, x, y + 1);
	else if (angle >= sw && angle < nw)
		change_door_tile(&map, x - 1, y);
	else if (angle >= nw && angle < ne)
		change_door_tile(&map, x, y - 1);
	else if (angle >= ne || angle < se)
		change_door_tile(&map, x + 1, y);
}

void	manage_door(t_game *game)
{
	int	x;
	int	y;

	x = (int)(game->player.x / game->tile_size);
	y = (int)(game->player.y / game->tile_size);
	if (game->player.key_press_o == true)
	{
		check_door_ahead(&game->map, x, y, game->player.angle);
		game->player.key_press_o = false;
	}
}
