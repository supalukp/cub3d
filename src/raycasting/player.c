/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 10:21:59 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/04 13:03:29 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

/**
 * Function: set_angle
 *
 * Converts a direction character (N, S, E, W) to
 * a corresponding player angle in radians.
 *
 * @param angle direction character
 * @return the angle in radians
 */
static double	set_angle(char angle)
{
	if (angle == 'N')
		return (3 * M_PI / 2);
	else if (angle == 'S')
		return (M_PI / 2);
	else if (angle == 'E')
		return (0);
	else if (angle == 'W')
		return (M_PI);
	return (0);
}

// static double	set_angle(t_cd dir)
// {
// 	if (dir == N)
// 		return (3 * M_PI / 2);
// 	else if (dir == S)
// 		return (M_PI / 2);
// 	else if (dir == E)
// 		return (0);
// 	else if (dir == W)
// 		return (M_PI);
// 	return (0);
// }

/**
 * Function: player_init
 *
 * Transform data from parsing (read a map file) to t_player
 * for player position and player movement.
 * Player position : -0.5 to start in the middle of tiles
 * Player angle : from parsing to see the direction and set it to angle
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	player_init(t_game *game)
{
	t_player	*player;

	player = &game->player;
	player->x = (5 - 0.5) * game->tile_size;
	player->y = (5 - 0.5) * game->tile_size;
	player->key_press_w = false;
	player->key_press_s = false;
	player->key_press_a = false;
	player->key_press_d = false;
	player->key_press_left = false;
	player->key_press_right = false;
	player->angle = set_angle('N');
}

// void	player_init(t_game *game, t_data *data)
// {
// 	t_player *player;

// 	player = &game->player;
// 	player->x = (data->p.x - 0.5) * game->tile_size;
// 	player->y = (data->p.y - 0.5) * game->tile_size;
// 	player->key_press_w = false;
// 	player->key_press_s = false;
// 	player->key_press_a = false;
// 	player->key_press_d = false;
// 	player->key_press_left = false;
// 	player->key_press_right = false;
// 	player->angle = set_angle(data->d);
// }
