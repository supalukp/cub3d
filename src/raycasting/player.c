/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 10:21:59 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/15 14:56:23 by spunyapr         ###   ########.fr       */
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

void	player_init(t_player *player)
{
	player->x = WIDTH / 2;
	player->y = HEIGHT / 2;
	player->key_press_w = false;
	player->key_press_s = false;
	player->key_press_a = false;
	player->key_press_d = false;
	player->key_press_left = false;
	player->key_press_right = false;
	player->angle = set_angle('E');
}
