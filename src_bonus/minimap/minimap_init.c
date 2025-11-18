/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 16:33:26 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/18 13:28:33 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap_bonus.h"
#include "raycasting_bonus.h"

/**
 * Function: minimap_init
 *
 * Initialize all parameters for the minimap, including size, colors, scaling,
 * and the player's position on the map.
 *
 *
 *
 * @param game Pointer to the main game structure containing player and map data
 * @return void
 */
void	minimap_init(t_game *game)
{
	t_minimap_bonus	*minimap;

	minimap = &game->minimap;
	minimap->width = 300;
	minimap->height = 300;
	minimap->tile_size = 20;
	minimap->color_wall = 0;
	minimap->color_door_closed = 0xFF0000;
	minimap->color_door_open = 0x00FF00;
	minimap->color_space = 0xFFFFFF;
	minimap->color_bg = 0x1D143E;
	minimap->player_map_x = game->player.x / game->tile_size;
	minimap->player_map_y = game->player.y / game->tile_size;
	minimap->center_x = minimap->width / 2;
	minimap->center_y = minimap->height / 2;
	minimap->blocks = 6;
	minimap->scale_x = (minimap->blocks * 2) / minimap->width;
	minimap->scale_y = (minimap->blocks * 2) / minimap->height;
}
