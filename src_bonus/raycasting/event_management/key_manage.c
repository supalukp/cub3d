/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_manage.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 13:02:03 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

/**
 * Function: key_press
 *
 * Handles key press events and updates player movement flags.
 *
 * @param keysym key code
 * @param game pointer to the main game structure
 * @return 0
 */
int	key_press(int keysym, t_game *game)
{
	if (keysym == KEY_ESC)
		ft_close(game);
	if (keysym == KEY_W)
		game->player.key_press_w = true;
	if (keysym == KEY_S)
		game->player.key_press_s = true;
	if (keysym == KEY_A)
		game->player.key_press_a = true;
	if (keysym == KEY_D)
		game->player.key_press_d = true;
	if (keysym == KEY_LEFT)
		game->player.key_press_left = true;
	if (keysym == KEY_RIGHT)
		game->player.key_press_right = true;
	if (keysym == KEY_O)
		game->player.key_press_o = true;
	return (0);
}

/**
 * Function: key_release
 *
 * Handles key release events and resets player movement flags.
 *
 * @param keysym key code
 * @param game pointer to the main game structure
 * @return 0
 */
int	key_release(int keysym, t_game *game)
{
	if (keysym == KEY_W)
		game->player.key_press_w = false;
	if (keysym == KEY_S)
		game->player.key_press_s = false;
	if (keysym == KEY_A)
		game->player.key_press_a = false;
	if (keysym == KEY_D)
		game->player.key_press_d = false;
	if (keysym == KEY_LEFT)
		game->player.key_press_left = false;
	if (keysym == KEY_RIGHT)
		game->player.key_press_right = false;
	if (keysym == KEY_O)
		game->player.key_press_o = false;
	return (0);
}

/**
 * Function: event_manage
 *
 * Registers keyboard and window close event hooks.
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	key_manage(t_game *game)
{
	mlx_hook(game->win_ptr, 17, 0, ft_close, game);
	mlx_hook(game->win_ptr, 2, 1L << 0, key_press, game);
	mlx_hook(game->win_ptr, 3, 1L << 1, key_release, game);
}
