/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:00:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/17 16:01:09 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static void	set_movement_step(t_game *game)
{
	t_ray *ray;

	ray = game->ray;
	if (ray->dir_x > 0)
		ray->step_x = 1;
	else if (ray->dir_x < 0)
		ray->step_x = -1;
	else if (ray->dir_x == 0)
		ray->step_x = 0;
	if (ray->dir_y > 0)
		ray->step_y = 1;
	else if (ray->dir_y < 0)
		ray->step_y = -1;
	else if (ray->dir_y == 0)
		ray->step_y = 0;
}

static void	calculate_first_dist(t_game *game)
{
	t_ray	*ray;
	double	edge_x;
	double	edge_y;

	ray = game->ray;
	if (ray->dir_x > 0)
		edge_x = (ray->map_x + 1) * game->tile_size;
	else
		edge_x = ray->map_x * game->tile_size;
	ray->first_dist_x = (edge_x - ray->r_x) / ray->dir_x;
	if (ray->dir_y > 0)
		edge_y = (ray->map_y + 1) * game->tile_size;
	else
		edge_y = ray->map_y * game->tile_size;
	ray->first_dist_y = (edge_y - ray->r_y) / ray->dir_y;
}

void	ray_init(t_game *game)
{
	t_ray *ray;

	ray = game->ray;
	ray->r_x = game->player.x;
	ray->r_y = game->player.y;
	ray->map_x = (int) game->player.x / game->tile_size;
	ray->map_y = (int) game->player.y / game->tile_size;
	ray->dir_x = cos(game->player.angle);
	ray->dir_y = sin(game->player.angle);
	set_movement_step(game);
	ray->one_unit_dist_x = game->tile_size / abs(ray->dir_x);
	ray->one_unit_dist_y = game->tile_size / abs(ray->dir_y);
	calculate_first_dist(game);
}
