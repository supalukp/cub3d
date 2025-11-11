/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/11 15:50:22 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"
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
		ft_close(game);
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

int	button_release(int button, int x, int y, t_game *game)
{
	(void) game;
	(void) x;
	(void) y;
	ft_printf("release\n");
	if (button == 1)
		ft_printf("clic gauche fin\n");
	if (button == 3)
		ft_printf("clic droit fin\n");
	return (0);
}

int	button_press(int button, int x, int y, t_game *game)
{
	(void) game;
	(void) x;
	(void) y;
	ft_printf("press\n");
	if (button == 1)
		ft_printf("clic gauche deb\n");
	if (button == 3)
		ft_printf("clic droit deb\n");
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
void	event_manage(t_game *game)
{
	mlx_hook(game->win_ptr, 17, 0, ft_close, game);
	mlx_hook(game->win_ptr, 2, 1L << 0, key_press, game);
	mlx_hook(game->win_ptr, 3, 1L << 1, key_release, game);
	mlx_hook(game->win_ptr, 4, 1L << 2, button_press, game);
	mlx_hook(game->win_ptr, 5, 1L << 3, button_release, game);
}


/*Evènement de type ButtonPress (souris):
int funct(int button, int x, int y, void *param);

Evènement de type MotionNotify (mouvement de la souris):
int funct(int x, int y, void *param);*/