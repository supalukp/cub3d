/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 10:21:59 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 15:53:02 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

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
	player->angle = M_PI / 2; // NEED function to calculate N E S W
}
