/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 16:59:06 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 15:59:53 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minimap_bonus.h"
#include "raycasting_bonus.h"

void	draw_minimap_bg(t_game *game)
{
	t_img	*bg;
	int		x;
	int		y;
	int		color;

	bg = &game->minimap_bg;
	y = 0;
	while (y < 300)
	{
		x = 0;
		while (x < 300)
		{
			color = get_texture_color(bg, x , y);
			if (color != SPRITE_BG)
				put_pixel(game, x, y, color);
			x++;
		}
		y++;
	}
}

void	draw_square_from_center(int x, int y, int size, t_game *game)
{
	int	start_y;
	int	start_x;
	int	end_y;
	int	end_x;

	start_y = y - (size / 2);
	start_x = x - (size / 2);
	end_y = start_y + size;
	end_x = start_x + size;
	y = start_y;
	while (y < end_y)
	{
		x = start_x;
		while (x < end_x)
		{
			put_pixel(game, x, y, 0xFF0000);
			x++;
		}
		y++;
	}
}

void	draw_line(t_game *game, int line_len, int color)
{
	double	x;
	double	y;
	double	start_y;
	double	start_x;
	int		step;

	step = 0;
	start_y = game->minimap.height / 2;
	start_x = game->minimap.width / 2;
	y = start_y;
	x = start_x;
	while (step < line_len)
	{
		put_pixel(game, (int)x, (int)y, color);
		x += cos(game->player.angle);
		y += sin(game->player.angle);
		step++;
	}
}
