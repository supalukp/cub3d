/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 17:09:59 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"
#include <math.h>
#include <X11/keysym.h>

int	key_press(int keysym, t_game *game)
{
	if (keysym == XK_Escape)
	{
		free_data(game);
		exit(1);
	}
	if (keysym == XK_w)
		game->player.key_press_w = true;
	if (keysym == XK_s)
		game->player.key_press_s = true;
	if (keysym == XK_a)
		game->player.key_press_a = true;
	if (keysym == XK_d)
		game->player.key_press_d = true;
	if (keysym == XK_Left)
		game->player.key_press_left = true;
	if (keysym == XK_Right)
		game->player.key_press_right = true;
	return (0);
}

int	key_release(int keysym, t_game *game)
{
	if (keysym == XK_w)
		game->player.key_press_w = false;
	if (keysym == XK_s)
		game->player.key_press_s = false;
	if (keysym == XK_a)
		game->player.key_press_a = false;
	if (keysym == XK_d)
		game->player.key_press_d = false;
	if (keysym == XK_Left)
		game->player.key_press_left = false;
	if (keysym == XK_Right)
		game->player.key_press_right = false;
	return (0);
}

static bool check_able_to_move(t_game *game, double new_x, double new_y)
{
	int tile_x;
	int tile_y;
	double	wall_distance;

	wall_distance = game->tile_size * 0.1;
	tile_x = (int)((new_x + wall_distance) / game->tile_size);
	tile_y = (int)((new_y) / game->tile_size);
	if (game->map[tile_y][tile_x] == '1')
		return (false);
	tile_x = (int)((new_x - wall_distance) / game->tile_size);
	tile_y = (int)(new_y / game->tile_size);
	if (game->map[tile_y][tile_x] == '1')
		return (false);
	tile_x = (int)((new_x) / game->tile_size);
	tile_y = (int)((new_y + wall_distance) / game->tile_size);
	if (game->map[tile_y][tile_x] == '1')
		return (false);
	tile_x = (int)((new_x) / game->tile_size);
	tile_y = (int)((new_y - wall_distance) / game->tile_size);
	if (game->map[tile_y][tile_x] == '1')
		return (false);
	return (true);
}

void	move_player(t_player *player, t_game *game)
{
	double	new_x;
	double	new_y;
	double	cos_angle;
	double	sin_angle;

	if (player->key_press_left)
	player->angle -= game->rotate_speed;
	if (player->key_press_right)
	player->angle += game->rotate_speed;
	if (player->angle > 2 * M_PI)
	player->angle = 0;
	if (player->angle < 0)
	player->angle = 2 * M_PI;
	new_x = player->x;
	new_y = player->y;
	cos_angle = cos(player->angle);
	sin_angle = sin(player->angle);
	if (player->key_press_w)
	{
		new_x += cos_angle * game->move_speed;
		new_y += sin_angle * game->move_speed;
	}
		// new_y -= game->move_speed;
	if (player->key_press_s)
	{
		new_x -= cos_angle * game->move_speed;
		new_y -= sin_angle * game->move_speed;
	}
		// new_y += game->move_speed;
	if (player->key_press_a)
	{
		new_x += cos_angle * game->move_speed;
		new_y -= sin_angle * game->move_speed;
	}
		// new_x -= game->move_speed;
	if (player->key_press_d)
	{
		new_x -= cos_angle * game->move_speed;
		new_y += sin_angle * game->move_speed;
	}
		// new_x += game->move_speed;

	if (check_able_to_move(game, new_x, player->y))
		player->x = new_x;
	if (check_able_to_move(game, player->x, new_y))
		player->y = new_y;
}

// void	move_player(t_player *player, t_game *game)
// {
// 	double	new_x;
// 	double	new_y;

// 	new_x = player->x;
// 	new_y = player->y;
// 	if (player->key_press_w)
// 		new_y -= game->move_speed;
// 	if (player->key_press_s)
// 		new_y += game->move_speed;
// 	if (player->key_press_a)
// 		new_x -= game->move_speed;
// 	if (player->key_press_d)
// 		new_x += game->move_speed;

// 	if (check_able_to_move(game, new_x, player->y))
// 		player->x = new_x;
// 	if (check_able_to_move(game, player->x, new_y))
// 		player->y = new_y;
// }
