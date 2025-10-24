/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 10:21:59 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/24 16:16:26 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static double	set_angle(char angle)
{
	if (angle == 'N')
		return (M_PI / 2);
	else if (angle == 'S')
		return (3 * M_PI / 2);
	else if (angle == 'E')
		return (0);
	else if (angle == 'W')
		return (M_PI);
	return (0);
}
/*
	Funciton : player_init(t_game *game, t_data *data)
	- transform data from parsing (read a map file) to t_player for player position and player movement
	- player position : -0.5 to start in the middle of tiles
	- player angle : read the data from parsing to see the direction and set it to angle
 */
void	player_init(t_game *game)
{
	t_player *player;

	player = &game->player;
	player->x = (6 - 0.5) * game->tile_size; // 1.5 == player position in map
	player->y = (6 - 0.5) * game->tile_size;
	player->key_press_w = false;
	player->key_press_s = false;
	player->key_press_a = false;
	player->key_press_d = false;
	player->key_press_left = false;
	player->key_press_right = false;
	player->angle = set_angle('S');
}
