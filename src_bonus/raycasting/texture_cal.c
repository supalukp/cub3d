/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_cal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:08:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/04 14:44:14 by eelissal         ###   ########lyon.fr   */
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
static void	set_wall_direction(t_game *game)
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

/**
 * Function: calculate_hit_point
 *
 * Calculate the exact point where the ray hits the wall in world coordinates.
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

static int	wall_tex_limit(int value, int max)
{
	if (value < 0)
		return (0);
	if (value >= max)
		return (max - 1);
	return (value);
}

/**
 * Function: texture_coordinate_point
 *
 * Convert the hit ratio into the corresponding texture X coordinate.
 * Fixed wall mirror effect.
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
	if ((wall->wall_side == S && game->ray.dir_y > 0) || (wall->wall_side == W
			&& game->ray.dir_x < 0))
	{
		wall->tex_x = game->textures[wall->wall_side].width - wall->tex_x - 1;
	}
	wall->tex_x = wall_tex_limit((int)wall->tex_x,
			game->textures[wall->wall_side].width - 1);
}

/**
 * Function: get_texture_color
 *
 * Get the color of a pixel from a given texture image at coordinates (x, y).
 *
 * @param texture Pointer to the texture image
 * @param x X coordinate in the texture
 * @param y Y coordinate in the texture
 * @return The color of the pixel as an unsigned int
 */
static unsigned int	get_texture_color(t_img *texture, int x, int y)
{
	char	*pixel;

	pixel = texture->addr + (y * texture->size_line + x * (texture->bpp / 8));
	return (*(unsigned int *)pixel);
}

void	draw_wall(t_game *game, t_wall *wall, int col)
{
	t_img	*tex;
	double	step;
	double	tex_pos;
	int		y;

	tex = &game->textures[wall->wall_side];
	step = 1.0 * tex->height / wall->wall_height;
	tex_pos = (wall->start_point - HEIGHT / 2 + wall->wall_height / 2) * step;
	y = wall->start_point;
	while (y < wall->end_point)
	{
		if (y >= 0 && y < HEIGHT)
		{
			wall->tex_y = wall_tex_limit((int)tex_pos, tex->height - 1);
			tex_pos += step;
			put_pixel(game, col, y, get_texture_color(tex, wall->tex_x,
					wall->tex_y));
		}
		y++;
	}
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
