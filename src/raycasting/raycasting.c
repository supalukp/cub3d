/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:11:07 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/21 13:57:07 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static bool	hit_wall(int x, int y, t_game *game)
{
	if (game->map[y][x] == '1')
		return (true);
	return (false);
}

void	calculate_lenght_to_wall(t_game *game)
{
	t_ray *ray;

	ray = &game->ray;
	while (!hit_wall(ray->map_x, ray->map_y, game))
	{
		if (ray->first_dist_x < ray->first_dist_y)
		{
			ray->first_dist_x += ray->one_unit_dist_x;
			ray->map_x += ray->step_x;
			ray->on_x_axis = true;
		}
		else
		{
			ray->first_dist_y += ray->one_unit_dist_y;
			ray->map_y += ray->step_y;
			ray->on_x_axis = false;
		}
		if (ray->map_x < 0 || ray->map_y < 0
			|| ray->map_x >= game->map_width
			|| ray->map_y >= game->map_height)
			break;
	}
	if (ray->on_x_axis == true)
		ray->total_distance = ray->first_dist_x - ray->one_unit_dist_x;
	else
		ray->total_distance = ray->first_dist_y - ray->one_unit_dist_y;
}

void	draw_line_ray(t_game *game, t_ray *ray, int line_len, int color)
{
    double x;
    double y;
    int step ;

	x = game->player.x;
	y = game->player.y;
	step = 0;
    while (step < line_len)
    {
        put_pixel(game, (int)x, (int)y, color);
        x += ray->dir_x;
        y -= ray->dir_y;
        step++;
    }
}

void	raycasting_2D(t_game *game)
{
	int		col;
	double	start_angle;
	double 	angle_step;
	double	ray_angle;

	col = 0;
	start_angle = game->player.angle - (FOV / 2);
	angle_step = FOV / WIDTH;
	while (col < WIDTH)
	{
		ray_angle = start_angle + (col * angle_step);
		ray_init(game);
		game->ray.dir_x = cos(ray_angle);
		game->ray.dir_y = sin(ray_angle);
		calculate_lenght_to_wall(game);
		draw_line_ray(game, &game->ray, game->ray.total_distance, 0xFFFFFF);
		col++;
	}
}
