/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_wall.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:40:03 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/12 21:59:30 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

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

void	draw_wall(t_game *game, t_wall *wall, int col)
{
	t_img	*tex;
	double	step;
	double	tex_pos;
	int		y;
	unsigned int color;
	t_color tex_color;
	double factor;

	if (wall->door == true)
		wall->wall_side = D;
	tex = &game->textures[wall->wall_side];
	step = 1.0 * tex->height / wall->wall_height;
	tex_pos = (wall->start_point - HEIGHT / 2 + wall->wall_height / 2) * step;
	y = wall->start_point;
	while (y < wall->end_point)
	{
		if (y >= 0 && y < HEIGHT)
		{
			wall->tex_y = wall_tex_limit((int)tex_pos, tex->height - 1);
			tex_pos += step;
			factor = calculate_brightness_factor(game->ray.total_distance, 150);
			color = get_texture_color(tex, wall->tex_x, wall->tex_y);
			tex_color = convert_to_rgb(color); // store color in t_color
			color = modify_color_opacity(tex_color, 0, factor); // call modify new color
			put_pixel(game, col, y, color);
		}
		y++;
	}
}
