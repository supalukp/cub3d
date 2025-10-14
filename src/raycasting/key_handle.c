/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 11:39:44 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"
#include <X11/keysym.h>

int	handle_input(int keysym, t_game *game)
{
	if (keysym == XK_Escape)
	{
		free_data(game);
		exit(1);
	}
	return (0);
}

int	key_press(int keycode, t_game *game)
{
	if (keycode == XK_Escape)
	{
		free_data(game);
		exit(1);
	}
	if (keycode == W)
		game->player.key_press_w = true;
	if (keycode == S)
		game->player.key_press_s = true;
	if (keycode == A)
		game->player.key_press_a = true;
	if (keycode == D)
		game->player.key_press_d = true;
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == W)
		game->player.key_press_w = false;
	if (keycode == S)
		game->player.key_press_s = false;
	if (keycode == A)
		game->player.key_press_a = false;
	if (keycode == D)
		game->player.key_press_d = false;
	return (0);
}

void	move_player(t_player *player)
{
	int	spreed;

	spreed = 5;
	if (player->key_press_w)
		player->y -= spreed;
	if (player->key_press_s)
		player->y += spreed;
	if (player->key_press_a)
		player->x -= spreed;
	if (player->key_press_d)
		player->x += spreed;
}
