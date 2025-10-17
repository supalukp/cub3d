/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:11:07 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/17 16:00:53 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

bool	hit_wall(double x, double y, t_game *game)
{
	double	x_map;
	double	y_map;

	x_map = x / game->tile_size;
	y_map = y / game->tile_size;

	if (game->map[(int)y_map][(int)x_map] == '1')
		return (true);
	return (false);
}
