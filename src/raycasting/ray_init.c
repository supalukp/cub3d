/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:00:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/21 17:19:27 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static void	set_movement_step(t_game *game)
{
	t_ray *ray;

	ray = &game->ray;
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
	ray = &game->ray;

	if (ray->dir_x < 0)
		ray->first_dist_x = (ray->r_x - ray->map_x * game->tile_size) * ray->one_unit_dist_x / game->tile_size;
	else
		ray->first_dist_x = ((ray->map_x + 1) * game->tile_size - ray->r_x) * ray->one_unit_dist_x / game->tile_size;

	if (ray->dir_y < 0)
		ray->first_dist_y = (ray->r_y - ray->map_y * game->tile_size) * ray->one_unit_dist_y / game->tile_size;
	else
		ray->first_dist_y = ((ray->map_y + 1) * game->tile_size - ray->r_y) * ray->one_unit_dist_y / game->tile_size;
}

static void	calculate_one_unit_dist(t_game *game)
{
	t_ray *ray;

	ray = &game->ray;
	ray->one_unit_dist_x = fabs(game->tile_size / ray->dir_x);
	ray->one_unit_dist_y = fabs(game->tile_size / ray->dir_y);
	// if (fabs(ray->dir_x) == 0)
    // 	ray->one_unit_dist_x = INFINITY;
	// else
	// 	ray->one_unit_dist_x = game->tile_size / fabs(ray->dir_x);
	// if (fabs(ray->dir_y) == 0)
    // 	ray->one_unit_dist_y = INFINITY;
	// else
	// 	ray->one_unit_dist_y = game->tile_size / fabs(ray->dir_y);
}

/*
	if one of dir_x/y is equal to 0, it means they are on 90 degree so it's only touching on axis
	dir_x = 0; move on y-axis = only y direction will touch the next point
*/
void	ray_init(t_game *game, double ray_angle)
{
	t_ray *ray;

	ray = &game->ray;
	ray->r_x = game->player.x;
	ray->r_y = game->player.y;
	ray->map_x = (int) ray->r_x / game->tile_size;
	ray->map_y = (int) ray->r_y  / game->tile_size;
	ray->dir_x = cos(ray_angle);
	ray->dir_y = sin(ray_angle);
	set_movement_step(game);
	calculate_one_unit_dist(game);
	calculate_first_dist(game);
}

void	print_ray_data(t_ray *ray)
{
	printf("ray->r_x = %f\n", ray->r_x);
	printf("ray->r_y = %f\n", ray->r_y);
	printf("ray->map_x = %d\n", ray->map_x);
	printf("ray->map_y = %d\n", ray->map_y);
	printf("ray->dir_x = %lf\n", ray->dir_x);
	printf("ray->dir_y = %lf\n", ray->dir_y);
	printf("ray->first_dist_x = %lf\n", ray->first_dist_x);
	printf("ray->first_dist_y = %lf\n", ray->first_dist_y);
	printf("ray->one_unit_dist_x = %lf\n", ray->one_unit_dist_x);
	printf("ray->one_unit_dist_y = %lf\n", ray->one_unit_dist_y);
	printf("ray->step_x = %d\n", ray->step_x);
	printf("ray->step_y = %d\n", ray->step_y);
}
