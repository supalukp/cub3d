/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:29:16 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/05 16:03:14 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap_bonus.h"

void	draw_minimap_window(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < MINIMAP_P_H)
	{
		x = 0;
		while (x <  MINIMAP_P_W)
		{
			put_pixel(game, x, y, 0xFFFFFF);
			x++;
		}
		y++;
	}
}

bool	is_in_real_map(int x, int y, t_game *game)
{
	if (x < 0 || x > game->map_width - 1)
		return (false);
	if (y < 0 || y > game->map_height - 1)
		return (false);
	return (true);
}

void	draw_mini_wall(t_game *game)
{
	int	x;
	int	y;
	int	map_x;
	int	map_y;
	double	draw_x;
	double	draw_y;

	y = 0;
	while (y < MINIMAP_H)
	{
		x = 0;
		while (x < MINIMAP_W)
		{
			map_x = (game->player.x / game->tile_size) + 0.5 - 8 + x;
			map_y = (game->player.y / game->tile_size) + 0.5 - 6 + y;
			if (is_in_real_map(map_x, map_y, game))
			{
				draw_x = game->player.x * MINI_TILE_SIZE;
				draw_y = game->player.y * MINI_TILE_SIZE;
				if (game->map[map_y][map_x] == '1')
					draw_square(x * MINI_TILE_SIZE, y * MINI_TILE_SIZE, MINI_TILE_SIZE, 0, game);
				else if (game->map[map_y][map_x] == '0')
					draw_square(x * MINI_TILE_SIZE, y * MINI_TILE_SIZE, MINI_TILE_SIZE, 0xB3B8BB, game);
				// draw_x = (x - (MINIMAP_W / 2)) * MINI_TILE_SIZE
				// - fmod(game->player.x, game->tile_size) / game->tile_size * MINI_TILE_SIZE + 160;
				// draw_y = (y - (MINIMAP_H / 2)) * MINI_TILE_SIZE
				// - fmod(game->player.y, game->tile_size) / game->tile_size * MINI_TILE_SIZE + 120;
				// if (game->map[map_y][map_x] == '1')
				// draw_square(draw_x, draw_y, MINI_TILE_SIZE, 0, game);
				// else if (game->map[map_y][map_x] == '0')
				// draw_square(draw_x, draw_maky, MINI_TILE_SIZE, 0xB3B8BB, game);
			}
			x++;
		}
		y++;
	}
}
