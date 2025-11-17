/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:11:07 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 14:07:59 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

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
