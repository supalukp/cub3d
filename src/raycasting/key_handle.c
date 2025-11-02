/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/02 14:13:12 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"
#include <math.h>
#include <X11/keysym.h>

/**
 * Function: key_press
 * 
 * Handles key press events and updates player movement flags.
 *
 * @param keysym key code from X11
 * @param game pointer to the main game structure
 * @return 0
 */
int	key_press(int keysym, t_game *game)
{
	if (keysym == XK_Escape)
		ft_close(game); // free parsing too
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

/**
 * Function: key_release
 * 
 * Handles key release events and resets player movement flags.
 *
 * @param keysym key code from X11
 * @param game pointer to the main game structure
 * @return 0
 */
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

/**
 * Function: check_able_to_move
 * 
 * Checks if the player can move to a new position without colliding with walls.
 *
 * @param game pointer to the main game structure
 * @param new_x new x-coordinate
 * @param new_y new y-coordinate
 * @return true if the position is valid, false if blocked
 */
static bool check_able_to_move(t_game *game, double new_x, double new_y)
{
	int tile_x;
	int tile_y;
	double	wall_distance;

	wall_distance = game->tile_size * 0.2;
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

/**
 * Function: move_player
 * 
 * Updates the player’s position & direction based on keyboard inputs and preventing movement through walls.
 *  
 * @param player pointer to player structure 
 * @param game pointer to the main game structure
 * @return void
 */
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
	// Keeps the angle within 0 - 2π radians
	if (player->angle > 2 * M_PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * M_PI;
	// Store current position
	new_x = player->x;
	new_y = player->y;
	cos_angle = cos(player->angle); // give x direction
	sin_angle = sin(player->angle); // give y direction
	if (player->key_press_w)
	{
		new_x += cos_angle * game->move_speed;
		new_y += sin_angle * game->move_speed;
	}
	if (player->key_press_s)
	{
		new_x -= cos_angle * game->move_speed;
		new_y -= sin_angle * game->move_speed;
	}
	if (player->key_press_a)
	{
		new_x += sin_angle * game->move_speed;
		new_y -= cos_angle * game->move_speed;
	}
	if (player->key_press_d)
	{
		new_x -= sin_angle * game->move_speed;
		new_y += cos_angle * game->move_speed;
	}
	// Check both x and y to make movement feel natural, player can walk diagonally into a wall, 
	// slide along it instead of stopping completely
	if (check_able_to_move(game, new_x, player->y))
		player->x = new_x;
	if (check_able_to_move(game, player->x, new_y))
		player->y = new_y;
}

/**
 * Function: event_manage
 * 
 * Registers keyboard and window close event hooks.
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	event_manage(t_game *game)
{
	mlx_hook(game->win_ptr, 17, 0, ft_close, game);
	mlx_hook(game->win_ptr, 2, 1L<<0, key_press, game);
	mlx_hook(game->win_ptr, 3, 1L<<1, key_release, game);
}
