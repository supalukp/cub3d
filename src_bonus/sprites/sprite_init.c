/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 11:18:18 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 13:21:42 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

static int	sprite_load(t_img *sprite, t_game *game)
{
	sprite->img = mlx_xpm_file_to_image(game->mlx_ptr, TORCH_PATH,
			&sprite->width, &sprite->height);
	if (!sprite->img)
	{
		display_err("Sprite sheet load failed", TORCH_PATH);
		return (ERROR);
	}
	sprite->addr = mlx_get_data_addr(sprite->img,
			&sprite->bpp, &sprite->size_line, &sprite->endian);
	return (SUCCESS);
}

int	sprite_init(t_game *game)
{
	t_sprites_bonus	*torch;

	torch = &game->sprite;
	torch->total_frames = 8;
	torch->frame_height = 64;
	torch->frame_width = 64;
	torch->current_frame = 0;
	torch->current_x = 0;
	torch->current_y = 0;
	torch->last_time_frame = get_current_time();
	img_default(&torch->img);
	if (sprite_load(&torch->img, game))
	{
		texture_free(game);
		return (ERROR);
	}
	return (SUCCESS);
}
