/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_cal.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:08:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/30 16:55:22 by spunyapr         ###   ########.fr       */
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

static void	calculate_hit_point(t_game *game, t_ray *ray, t_wall *wall)
{
	wall->hit_x = (ray->r_x + ray->total_distance * ray->dir_x) / game->tile_size;
	wall->hit_y = (ray->r_y + ray->total_distance * ray->dir_y) / game->tile_size;
	// printf("r_x = %f\n", game->ray.r_x);
	// printf("r_y = %f\n", game->ray.r_y);
	// printf("hit_x = %f\n", game->wall.hit_x);
	// printf("hit_y = %f\n", game->wall.hit_y);
}

static void	get_wall_hit_ratio(t_wall *wall)
{
	wall->hit_ratio_x = wall->hit_x - floor(wall->hit_x);
	wall->hit_ratio_y = wall->hit_y - floor(wall->hit_y);
	// printf("hit_ratio_x = %f\n", wall->hit_ratio_x);
	// printf("hit_ratio_y = %f\n", wall->hit_ratio_y);
}

static void	texture_coordinate_point(t_game *game, t_wall *wall)
{
	// tex_x
	if (wall->wall_side == N || wall->wall_side == S)
		wall->tex_x = wall->hit_ratio_x * game->textures[wall->wall_side].width;
	else
		wall->tex_x = wall->hit_ratio_y * game->textures[wall->wall_side].width;
	if (wall->wall_side == E || wall->wall_side == S)
		wall->tex_x = game->textures[wall->wall_side].width - wall->tex_x - 1;
}

static unsigned int	get_texture_color(t_img *texture, int x, int y)
{
	char	*pixel;

	pixel = texture->addr + (y * texture->size_line + x * (texture->bpp / 8));
	return (*(unsigned int *)pixel);
}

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
			color = get_texture_color(&game->textures[wall->wall_side], wall->tex_x, wall->tex_y);
			put_pixel(game, col, i, color);
		}
		i++;
	}
}

void texture_calculate(t_game *game, int col)
{
	set_wall_direction(game);
	calculate_hit_point(game, &game->ray, &game->wall);
	get_wall_hit_ratio(&game->wall);
	texture_coordinate_point(game, &game->wall);
	draw_wall(game, &game->wall, col);
}
