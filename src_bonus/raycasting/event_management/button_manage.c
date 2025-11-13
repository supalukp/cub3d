/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   button_manage.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 15:54:00 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 15:56:26 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

int	button_release(int button, int x, int y, t_game *game)
{
	(void) game;
	(void) x;
	(void) y;
	if (button == 1)
		game->player.mouse_click = false;
	return (0);
}

int	button_press(int button, int x, int y, t_game *game)
{
	(void) game;
	(void) x;
	(void) y;
	if (button == 1)
	{
		game->player.mouse_click = true;
		game->player.mouse_x = x;
	}
	return (0);
}

int	motion_notify(int x, int y, t_game *game)
{
	(void) y;
	if (!game->player.mouse_click)
		return (0);
	game->player.mouse_x = x;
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
void	button_manage(t_game *game)
{
	mlx_hook(game->win_ptr, 4, 1L << 2, button_press, game);
	mlx_hook(game->win_ptr, 5, 1L << 3, button_release, game);
	mlx_hook(game->win_ptr, 6, 1L << 6, motion_notify, game);
}
