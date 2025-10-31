/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 16:00:37 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/31 10:03:41 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

/**
 * Function: set_movement_step
 * 
 * Determines the direction (step) the ray will move along X and Y axes
 * based on the ray direction.
 *
 * @param game pointer to the main game structure
 * @return void
 */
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

/**
 * Function: calculate_first_dist
 * 
 * Calculates the distance from the player position to the first vertical
 * and horizontal grid lines along the ray.
 *
 * @param game pointer to the main game structure
 * @return void
 */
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

/**
 * Function: calculate_one_unit_dist
 * 
 * Calculates how far the ray must travel to go 
 * - from one vertical line to the next 
 * - from one horizontal line to the next
 * Sets distance to INFINITY if the ray is exactly vertical or horizontal (for not devide by 0).
 * double/float fabs(double/float) : absolute value of floating-point number (for non negative number)
 * 
 * @param game pointer to the main game structure
 * @return void
 */
static void	calculate_one_unit_dist(t_game *game)
{
	t_ray *ray;

	ray = &game->ray;
	if (ray->dir_x == 0)
    	ray->one_unit_dist_x = INFINITY;
	else
		ray->one_unit_dist_x = game->tile_size / fabs(ray->dir_x);
	if (ray->dir_y == 0)
    	ray->one_unit_dist_y = INFINITY;
	else
		ray->one_unit_dist_y = game->tile_size / fabs(ray->dir_y);
}

/**
 * Function: ray_init
 * 
 * Initializes a ray for a given angle: sets player position, player position in map coordinate,
 * ray direction, step direction, distance per grid unit, and distance to first grid lines.
 * 
 * If dir_x or dir_y is 0, the ray is pointing exactly along one axis. 
 * For example, if dir_x = 0, the ray moves only along the Y-axis, 
 * so only the Y direction will advance to the next grid point.
 *
 * @param game pointer to the main game structure
 * @param ray_angle the angle of the current ray
 * @return void
 */
void	ray_init(t_game *game, double ray_angle)
{
	t_ray *ray;

	ray = &game->ray;
	ray->r_x = game->player.x; // player position in pixel
	ray->r_y = game->player.y;
	ray->map_x = (int) ray->r_x / game->tile_size; // player position in map coordinate
	ray->map_y = (int) ray->r_y  / game->tile_size;
	ray->dir_x = cos(ray_angle); // ray direction
	ray->dir_y = sin(ray_angle);
	set_movement_step(game); // next move directio (left/right/up/down) on map
	calculate_one_unit_dist(game); // 
	calculate_first_dist(game);
}

#include <stdio.h>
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
