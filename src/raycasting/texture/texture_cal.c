/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_cal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:08:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/18 12:56:20 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

/**
 * Function: set_wall_direction
 *
 * Check which wall side (N S E W) the ray hit.
 * This is used for textures rendering.
 *
 * @param game pointer to the main game structure
 * @return void
 */
static void	set_wall_direction(t_game *game)
{
	t_ray	*ray;

	ray = &game->ray;
	if (ray->on_x_axis)
	{
		if (ray->dir_x > 0)
			game->wall.wall_side = W;
		else
			game->wall.wall_side = E;
	}
	else
	{
		if (ray->dir_y > 0)
			game->wall.wall_side = N;
		else
			game->wall.wall_side = S;
	}
}

/**
 * Function: calculate_hit_point
 *
 * Calculate the exact point where the ray hits the wall.
 * ex. wall->hit_x = 5.3558 in map coordinate (1 unit)
 * This hit point will be subtract by floor(hit_x)
 * to get the fractional part (5.3558 - 5 = 0.3558) = ~35%
 *
 * @param game Pointer to the main game structure
 * @param ray Pointer to the ray structure
 * @param wall Pointer to the wall structure
 * @return void
 */
static void	calculate_hit_point(t_game *game, t_ray *ray, t_wall *wall)
{
	wall->hit_x = (ray->r_x + ray->total_distance * ray->dir_x)
		/ game->tile_size;
	wall->hit_y = (ray->r_y + ray->total_distance * ray->dir_y)
		/ game->tile_size;
}

/**
 * Function: get_wall_hit_ratio
 *
 * Calculate the ratio of the hit point within the wall tile.
 * This ratio (0.0 - 1.0) is used to determine thectexture coordinate.
 *
 * @param wall Pointer to the wall structure
 * @return void
 */
static void	subtract_fractional_part(t_wall *wall)
{
	wall->hit_frac_x = wall->hit_x - floor(wall->hit_x);
	wall->hit_frac_y = wall->hit_y - floor(wall->hit_y);
}

/**
 * Function: texture_coordinate_point
 *
 * Convert the hit ratio into the corresponding texture X coordinate.
 * Fixed wall mirror effect.
 * ex. hit_frace * tex.width = 0.3558 * 600;
 * to know where to start getting texture
 * wall_tex_limit is check that tex_x must be between 0 - tex.width - 1
 *
 * @param game Pointer to the main game structure
 * @param wall Pointer to the wall structure
 * @return void
 */
static void	tex_x_coordinate_point(t_game *game, t_wall *wall)
{
	if (wall->wall_side == N || wall->wall_side == S)
		wall->tex_x = wall->hit_frac_x * game->textures[wall->wall_side].width;
	else
		wall->tex_x = wall->hit_frac_y * game->textures[wall->wall_side].width;
	if ((wall->wall_side == N && game->ray.dir_y > 0) || (wall->wall_side == E
			&& game->ray.dir_x < 0))
	{
		wall->tex_x = game->textures[wall->wall_side].width - wall->tex_x - 1;
	}
	wall->tex_x = wall_tex_limit((int)wall->tex_x,
			game->textures[wall->wall_side].width - 1);
}

/**
 * Function: texture_calculate
 *
 * Perform all necessary calculations to determine the correct texture mapping
 * for the current ray.
 *
 * @param game Pointer to the main game structure
 * @return void
 */
void	texture_calculate(t_game *game)
{
	set_wall_direction(game);
	calculate_hit_point(game, &game->ray, &game->wall);
	subtract_fractional_part(&game->wall);
	tex_x_coordinate_point(game, &game->wall);
}
