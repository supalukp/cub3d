/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:11:07 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/20 16:54:00 by spunyapr         ###   ########.fr       */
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
			ray->side = 0;
		}
		else
		{
			ray->first_dist_y += ray->one_unit_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1; 
		}
		if (ray->map_x < 0 || ray->map_y < 0
			|| ray->map_x >= game->map_width
			|| ray->map_y >= game->map_height)
			return;
	}
	if (ray->side == 0)
		ray->total_distance = ray->first_dist_x - ray->one_unit_dist_x;
	else
		ray->total_distance = ray->first_dist_y - ray->one_unit_dist_y;
}

void	draw_ray(t_game *game, t_player *player, t_ray *ray, int color)
{
	double	start_x;
	double	start_y;
	double	end_x;
	double	end_y;

	start_x = player->x;
	start_y = player->y;
	end_x = player->x + ray->dir_x * ray->total_distance;
	end_y = player->y + ray->dir_y * ray->total_distance;
	
	double	dx = end_x - start_x;
	double	dy = end_y - start_y;
	double	steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
	double	x_inc = dx / steps;
	double	y_inc = dy / steps;

	double x = start_x;
	double y = start_y;

	for (int i = 0; i <= (int)steps; i++)
	{
		put_pixel(game, (int)x, (int)y, color);
		x += x_inc;
		y += y_inc;
	}
}

void	raycasting(t_game *game)
{
	int		col;
	double	start_angle;
	double 	angle_step;
	double	ray_angle;
	
	start_angle = game->player.angle - (FOV * 0.5);
	angle_step = FOV / WIDTH;
	col = 0;
	while (col < WIDTH)
	{
		ray_angle = start_angle + (col * angle_step);
		game->ray.dir_x = cos(ray_angle);
		game->ray.dir_y = sin(ray_angle);
		ray_init(game);
		calculate_lenght_to_wall(game);
		draw_ray(game, &game->player, &game->ray, 0x00FF00);
		col++;
	}
}


