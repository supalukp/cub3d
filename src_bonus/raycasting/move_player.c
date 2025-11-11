/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 12:52:33 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/11 16:14:54 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"


static bool	is_inside_door(t_game *game, int tile_x, int tile_y)
{
	int	player_map_x;
	int	player_map_y;

	player_map_x = game->player.x / game->tile_size;
	player_map_y = game->player.y / game->tile_size;
	if (player_map_x == tile_x && player_map_y == tile_y)
		return (true);
	return (false);
}

static bool	is_moveable_tile(t_game *game, int x, int y)
{
	char tile;
	
	tile = game->map[y][x];
	if (tile == '1')
		return (false);
	if (tile == 'D' && !is_inside_door(game, x, y))
		return (false);
	return (true);
}

static	bool	check_able_to_move(t_game *game, double new_x, double new_y)
{
	int		tile_x;
	int		tile_y;
	double	wall_distance;
	
	wall_distance = game->tile_size * 0.05;
	tile_x = (int)((new_x + wall_distance) / game->tile_size);
	tile_y = (int)((new_y) / game->tile_size);
	if (!is_moveable_tile(game, tile_x, tile_y))
		return (false);
	tile_x = (int)((new_x - wall_distance) / game->tile_size);
	tile_y = (int)(new_y / game->tile_size);
	if (!is_moveable_tile(game, tile_x, tile_y))
		return (false);
	tile_x = (int)((new_x) / game->tile_size);
	tile_y = (int)((new_y + wall_distance) / game->tile_size);
	if (!is_moveable_tile(game, tile_x, tile_y))
		return (false);
	tile_x = (int)((new_x) / game->tile_size);
	tile_y = (int)((new_y - wall_distance) / game->tile_size);
	if (!is_moveable_tile(game, tile_x, tile_y))
		return (false);
	return (true);
}

static void	rotate_player(t_player *player, t_game *game)
{
	if (player->key_press_left)
		player->angle -= game->rotate_speed;
	if (player->key_press_right)
		player->angle += game->rotate_speed;
	if (player->angle > 2 * M_PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * M_PI;
}

static	void	cal_new_position(t_player *player, t_game *game,
	double *new_x, double *new_y)
{
	double	cos_angle;
	double	sin_angle;

	cos_angle = cos(player->angle);
	sin_angle = sin(player->angle);
	if (player->key_press_w)
	{
		*new_x += cos_angle * game->move_speed;
		*new_y += sin_angle * game->move_speed;
	}
	if (player->key_press_s)
	{
		*new_x -= cos_angle * game->move_speed;
		*new_y -= sin_angle * game->move_speed;
	}
	if (player->key_press_a)
	{
		*new_x += sin_angle * game->move_speed;
		*new_y -= cos_angle * game->move_speed;
	}
	if (player->key_press_d)
	{
		*new_x -= sin_angle * game->move_speed;
		*new_y += cos_angle * game->move_speed;
	}
}

/**
 * Function: move_player
 *
 * Updates the player’s position & direction based on keyboard inputs
 * and preventing movement through walls.
 *
 * @param player pointer to player structure
 * @param game pointer to the main game structure
 * @return void
 */
void	move_player(t_player *player, t_game *game)
{
	double	new_x;
	double	new_y;

	rotate_player(player, game);
	new_x = player->x;
	new_y = player->y;
	cal_new_position(player, game, &new_x, &new_y);
	if (check_able_to_move(game, new_x, player->y))
		player->x = new_x;
	if (check_able_to_move(game, player->x, new_y))
		player->y = new_y;
}
