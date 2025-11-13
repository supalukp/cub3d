/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 16:33:26 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/10 16:45:35 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "minimap_bonus.h"
#include "raycasting_bonus.h"

void	minimap_init(t_game *game)
{
	t_minimap_bonus	*minimap;

	minimap = &game->minimap;
	minimap->width = 320;
	minimap->height = 320;
	minimap->tile_size = 20;
	minimap->color_wall = 0;
	minimap->color_door_closed = 0x5C1E1C;
	minimap->color_door_open = 0x915237;
	minimap->color_space = 0xFFFFFF;
	minimap->color_bg = 0x12314f;
	minimap->player_map_x = game->player.x / game->tile_size;
	minimap->player_map_y = game->player.y / game->tile_size;
	minimap->center_x = minimap->width / 2;
	minimap->center_y = minimap->height / 2;
	minimap->blocks = 6;
	minimap->scale_x = (minimap->blocks * 2) / minimap->width;
	minimap->scale_y = (minimap->blocks * 2) / minimap->height;
}
