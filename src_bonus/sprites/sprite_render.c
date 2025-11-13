/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 15:14:20 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 13:22:59 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

void	update_frames(t_game *game, long duration)
{
	t_sprites_bonus	*sprite;
	int				row;
	int				col;

	sprite = &game->sprite;
	if (get_current_time() - sprite->last_time_frame >= duration)
	{
		sprite->last_time_frame = get_current_time();
		row = sprite->current_frame / 4;
		col = sprite->current_frame % 4;
		sprite->current_x = col * sprite->frame_width;
		sprite->current_y = row * sprite->frame_height;
		sprite->current_frame = (sprite->current_frame + 1)
			% sprite->total_frames;
	}
}

static void	render_scale_up(t_game *game, int color, int x, int y)
{
	int	i;
	int	j;
	int	scale;

	i = 0;
	scale = 10;
	while (i < scale)
	{
		j = 0;
		while (j < scale)
		{
			if (color != SPRITE_BG)
				put_pixel(game, 600 + (x * scale) + i, 200
					+ (y * scale) + j, color);
			j++;
		}
		i++;
	}
}

void	draw_torch(t_game *game)
{
	t_sprites_bonus	*torch;
	int				x;
	int				y;
	int				color;

	torch = &game->sprite;
	y = 0;
	while (y < torch->frame_height)
	{
		x = 0;
		while (x < torch->frame_width)
		{
			color = get_texture_color(&torch->img,
					x + torch->current_x, y + torch->current_y);
			render_scale_up(game, color, x, y);
			x++;
		}
		y++;
	}
}
