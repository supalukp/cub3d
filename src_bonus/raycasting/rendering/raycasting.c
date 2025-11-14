/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:11:07 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/14 17:04:36 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

/**
 * Function: hit_wall
 *
 * Checks if the given map coordinates correspond to a wall.
 *
 * @param x X-coordinate in the map
 * @param y Y-coordinate in the map
 * @param game pointer to the main game structure
 * @return true if there is a wall, else false
 */
static bool	hit_wall(int x, int y, t_game *game)
{
	if (game->map[y][x] == 'D')
	{
		game->wall.door = 1;
		return (true);
	}
	if (game->map[y][x] == 'd' && game->map[(int) game->ray.r_y / (int) game->tile_size][(int) game->ray.r_x / (int) game->tile_size] != 'd')
	{
		game->wall.door = 2;
		return (true);
	}
	// if (game->map[y][x] == 'd' && game->map[(int) game->ray.r_y / (int) game->tile_size][(int) game->ray.r_x / (int) game->tile_size] == 'd')
	// {
	// 	game->wall.inside_door = 3;
	// 	return (false);
	// }
	if (game->map[y][x] == '1')
		return (true);
	return (false);
}

#include <stdio.h>
/**
 * Function: calculate_lenght_to_wall
 *
 * Performs DDA raycasting to find the distance from
 * the player to the nearest wall.
 * Updates ray->total_distance and ray->on_x_axis.
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	calculate_lenght_to_wall(t_game *game)
{
	t_ray	*ray;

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
		if (ray->map_x < 0 || ray->map_y < 0 || ray->map_x >= game->map_width
			|| ray->map_y >= game->map_height)
			break ;
	}
	if (is_opened_door(game->map[ray->map_y][ray->map_x]) == true && is_inside_door(game, ray->map_x, ray->map_y))
	{
		if (ray->on_x_axis == true)
			ray->total_distance = ray->first_dist_x;
		else
			ray->total_distance = ray->first_dist_y;
	}
	else if (ray->on_x_axis == true)
		ray->total_distance = ray->first_dist_x - ray->one_unit_dist_x;
	else
		ray->total_distance = ray->first_dist_y - ray->one_unit_dist_y;
	// printf("Total dist: %f\n", ray->total_distance);
}

/**
 * Function: draw_vertical_line
 *
 * Draws a vertical slice of the wall at the given screen column.
 * Only draws pixels between wall->start_point and wall->end_point.
 *
 * @param col the column of the screen to draw
 * @param game pointer to the main game structure
 * @return void
 */
void	draw_vertical_line(int col, t_game *game)
{
	t_wall	*wall;
	int		y;

	y = 0;
	wall = &game->wall;
	while (y < HEIGHT)
	{
		if (y >= wall->start_point && y <= wall->end_point)
			put_pixel(game, col, (int)y, 0xAEDFFD);
		y++;
	}
}

/**
 * Function: calculate_wall_height
 *
 * Calculates the height of the wall slice on screen based on distance.
 * Fixed fish-eye and sets wall->start_point and wall->end_point.
 *
 * @param game pointer to the main game structure
 * @param ray_angle the angle of the current ray
 * @return void
 */
void	calculate_wall_height(t_game *game, double ray_angle)
{
	t_wall	*wall;

	wall = &game->wall;
	wall->dist_fixed_fish_eye = game->ray.total_distance
		* cos(game->player.angle - ray_angle);
	wall->wall_height = (game->tile_size / wall->dist_fixed_fish_eye)
		* (WIDTH / 2) / tan(game->fov_radians / 2);
	wall->start_point = (HEIGHT - wall->wall_height) / 2;
	if (wall->start_point < 0)
		wall->start_point = 0;
	wall->end_point = (HEIGHT + wall->wall_height) / 2;
	if (wall->end_point >= HEIGHT)
		wall->end_point = HEIGHT - 1;
}

/**
 * Function: raycasting
 *
 * Main rendering loop: casts rays for every column of the screen,
 * calculates wall distances, sets wall direction, calculates wall height,
 * calculate texture coordinates and renders wall with correct wall texture.
 *
 * @param game pointer to the main game structure
 * @return void
 */
void	raycasting(t_game *game)
{
	int		col;
	double	start_angle;
	double	angle_step;
	double	ray_angle;
	double	brightness_factor;

	col = 0;
	start_angle = game->player.angle - (game->fov_radians / 2);
	angle_step = game->fov_radians / WIDTH;
	while (col < WIDTH)
	{
		ray_angle = start_angle + (col * angle_step);
		ray_init(game, ray_angle);
		
		calculate_lenght_to_wall(game);
		calculate_wall_height(game, ray_angle);
		texture_calculate(game);
		brightness_factor = calculate_brightness_factor
			(game->ray.total_distance, 200);
		draw_wall(game, &game->wall, col, brightness_factor);
		col++;
	}
}
