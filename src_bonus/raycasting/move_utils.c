/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 16:24:07 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/11 16:25:33 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <raycasting_bonus.h>

static	bool	is_inside_door(t_game *game, int tile_x, int tile_y)
{
	int	player_map_x;
	int	player_map_y;

	player_map_x = game->player.x / game->tile_size;
	player_map_y = game->player.y / game->tile_size;
	if (player_map_x == tile_x && player_map_y == tile_y)
		return (true);
	return (false);
}

bool	is_moveable_tile(t_game *game, int x, int y)
{
	char	tile;

	tile = game->map[y][x];
	if (tile == '1')
		return (false);
	if (tile == 'D' && !is_inside_door(game, x, y))
		return (false);
	return (true);
}
