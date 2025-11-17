/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:29:16 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 12:53:07 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap_bonus.h"
#include "raycasting_bonus.h"

int	get_object_color(t_game *game, int tile_x, int tile_y)
{
	t_minimap_bonus	*minimap;

	minimap = &game->minimap;
	if (tile_x < 0 || tile_x >= game->map_width
		|| tile_y < 0 || tile_y >= game->map_height
		|| game->map[tile_y][tile_x] == ' ')
		return (minimap->color_bg);
	else if (game->map[tile_y][tile_x] == '1')
		return (minimap->color_wall);
	else if (game->map[tile_y][tile_x] == 'D')
		return (minimap->color_door_closed);
	else if (game->map[tile_y][tile_x] == 'd')
		return (minimap->color_door_open);
	else
		return (minimap->color_space);
}

void	minimap(t_game *game)
{
	int		x;
	int		y;
	double	world_x;
	double	world_y;

	minimap_init(game);
	y = 0;
	while (y < game->minimap.height)
	{
		x = 0;
		while (x < game->minimap.width)
		{
			world_x = game->minimap.player_map_x - game->minimap.blocks
				+ (x * game->minimap.scale_x);
			world_y = game->minimap.player_map_y - game->minimap.blocks
				+ (y * game->minimap.scale_y);
			put_pixel(game, x, y, get_object_color(game,
					(int)floor(world_x), (int)floor(world_y)));
			x++;
		}
		y++;
	}
	draw_square_from_center((int)game->minimap.center_x,
		(int)game->minimap.center_y, 8, game);
	draw_line(game, 20, 0xFF0000);
}
