/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_cal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:08:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/03 13:42:32 by spunyapr         ###   ########.fr       */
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
	t_ray *ray;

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
	wall->hit_x = (ray->r_x + ray->total_distance * ray->dir_x) / game->tile_size;
	wall->hit_y = (ray->r_y + ray->total_distance * ray->dir_y) / game->tile_size;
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
static void	get_wall_hit_ratio(t_wall *wall)
{
	wall->hit_ratio_x = wall->hit_x - floor(wall->hit_x);
	wall->hit_ratio_y = wall->hit_y - floor(wall->hit_y);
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
static void	texture_coordinate_point(t_game *game, t_wall *wall)
{
	if (wall->wall_side == N || wall->wall_side == S)
		wall->tex_x = wall->hit_ratio_x * game->textures[wall->wall_side].width;
	else
		wall->tex_x = wall->hit_ratio_y * game->textures[wall->wall_side].width;

	if (wall->wall_side == S || wall->wall_side == W)
		wall->tex_x = game->textures[wall->wall_side].width - wall->tex_x - 1;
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

/**
 * Function: draw_wall
 *
 * Draw a vertical column of the wall on the screen.
 * For each pixel, draw the correct texture pixel using calculated tex_x and tex_y.
 *
 * @param game Pointer to the main game structure
 * @param wall Pointer to the wall structure
 * @param col The screen column (X coordinate) to draw the wall
 * @return void
 */
void	draw_wall(t_game *game, t_wall *wall, int col)
{
	int		i;
	int		color;
	double	wall_pos;

	i = wall->start_point;
	while (i < wall->end_point)
	{
		if (i >= 0 && i < HEIGHT)
		{
			wall_pos = (i - wall->start_point) / (double)wall->wall_height;
			wall->tex_y = (int)(wall_pos * game->textures[wall->wall_side].height);
			// TODO texture y when not draw full img
			// if zoom not copy tex_y from the top
			color = get_texture_color(&game->textures[wall->wall_side], wall->tex_x, wall->tex_y);
			put_pixel(game, col, i, color);
		}
		i++;
	}
}

/**
 * Function: texture_calculate
 *
 * Perform all necessary calculations to determine the correct texture mapping for the current ray.
 *
 * @param game Pointer to the main game structure
 * @return void
 */
void texture_calculate(t_game *game)
{
	set_wall_direction(game);
	calculate_hit_point(game, &game->ray, &game->wall);
	get_wall_hit_ratio(&game->wall);
	texture_coordinate_point(game, &game->wall);
}
