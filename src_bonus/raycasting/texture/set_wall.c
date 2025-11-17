/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_wall.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 14:22:09 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 14:23:43 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

/**
 * Function: set_wall_direction
 *
 * Check which wall side (N S E W) the ray hit.
 * This is used for textures rendering.
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	set_wall_direction(t_game *game)
{
	t_ray	*ray;

	ray = &game->ray;
	if (ray->on_x_axis)
	{
		if (ray->dir_x > 0)
			game->wall.wall_side = E;
		else
			game->wall.wall_side = W;
	}
	else
	{
		if (ray->dir_y > 0)
			game->wall.wall_side = S;
		else
			game->wall.wall_side = N;
	}
}

void	set_door_texture(t_wall *wall)
{
	if (wall->door == 1)
		wall->wall_side = D;
	else if (wall->door == 2)
		wall->wall_side = d;
}
