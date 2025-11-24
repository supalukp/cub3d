/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_wall.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:28:28 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/24 11:54:51 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int	wall_tex_limit(int value, int max)
{
	if (value < 0)
		return (0);
	if (value >= max)
		return (max - 1);
	return (value);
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
unsigned int	get_texture_color(t_img *texture, int x, int y)
{
	char	*pixel;

	pixel = texture->addr + (y * texture->size_line + x * (texture->bpp / 8));
	return (*(unsigned int *)pixel);
}

/**
 * Function: draw_wall
 *
 * Draws a vertical slice of a wall on the screen with proper texture mapping.
 * The function maps the wall texture to the height of the wall slice and
 * draws each pixel from the start point to the end point on a given column.
 *
 * step = how much to move in the texture for each pixel drawn on the screen
 * Texture height: 64 px, Wall height : 128 px, step = 0.5
 *
 * @param game Pointer to the game structure
 * @param wall Pointer to the wall structure containing wall height,
 * start/end points, and texture info
 * @param col The screen column (x coordinate) where the wall slice will be drawn
 */
void	draw_wall(t_game *game, t_wall *wall, int col)
{
	t_img	*tex;
	double	step;
	double	tex_pos;
	int		y;

	tex = &game->textures[wall->wall_side];
	step = (double) tex->height / wall->wall_height;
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
