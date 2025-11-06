/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 13:30:28 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/06 14:32:31 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"
#include "minimap_bonus.h"

// static void	draw_map(t_game *game)
// {
// 	char	**map;
// 	int		x;
// 	int		y;

// 	map = game->map;
// 	y = 0;
// 	while (map[y])
// 	{
// 		x = 0;
// 		while (map[y][x])
// 		{
// 			if (map[y][x] == '1')
// 				draw_square(x * game->minimap_tile_size,
// 					y * game->minimap_tile_size, game->minimap_tile_size,
// 					0x000000, game);
// 			else
// 				draw_square(x * game->minimap_tile_size,
// 					y * game->minimap_tile_size, game->minimap_tile_size,
// 					0xC7CACE, game);
// 			x++;
// 		}
// 		y++;
// 	}
// }

// void	draw_square_from_center(int x, int y, int size, t_game *game)
// {
// 	int	start_y;
// 	int	start_x;
// 	int	end_y;
// 	int	end_x;

// 	start_y = y - (size / 2);
// 	start_x = x - (size / 2);
// 	end_y = start_y + size;
// 	end_x = start_x + size;
// 	y = start_y;
// 	while (y < end_y)
// 	{
// 		x = start_x;
// 		while (x < end_x)
// 		{
// 			put_pixel(game, x, y, 0xFF0000);
// 			x++;
// 		}
// 		y++;
// 	}
// }

// void	draw_line(t_game *game, int line_len, int color)
// {
// 	double	x;
// 	double	y;
// 	double	start_y;
// 	double	start_x;
// 	int		step;

// 	step = 0;
// 	// start_y = ((game->player.y / game->tile_size) + 0.5)  * MINI_TILE_SIZE / 2;
// 	// start_x = ((game->player.x / game->tile_size) + 0.5) * MINI_TILE_SIZE / 2;
// 	y = start_y;
// 	x = start_x;
// 	while (step < line_len)
// 	{
// 		put_pixel(game, (int)x, (int)y, color);
// 		x += cos(game->player.angle);
// 		y += sin(game->player.angle);
// 		step++;
// 	}
// }

// void	draw_minimap(t_game *game)
// {
// 	draw_map(game);
// 	draw_square_from_center(game->player.x / game->tile_size * game->minimap_tile_size,
// 		game->player.y / game->tile_size * game->minimap_tile_size, 5, game);
// 	draw_line(game, 20, 0xFF0000);
// }
