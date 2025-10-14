/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:00:31 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 11:40:38 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

void	put_pixel(t_game *game, int x, int y, int color)
{
	int	index;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	// pixel = game->img->addr + (y * game->img->line_len + x * (game->img->bpp / 8));
	// *(unsigned int *)pixel = color;
	index = y * game->img->size_line + x * game->img->bpp / 8;
	game->img->addr[index] = color & 0xFF;
	game->img->addr[index + 1] = (color >> 8) & 0xFF;
	game->img->addr[index + 2] = (color >> 16) & 0xFF;
}

void	draw_square(int x, int y, int size, int color, t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			put_pixel(game, x + i, y + j, color);
			j++;
		}
		i++;
	}
}

void	clean_window(t_game *game)
{
	int x;
	int y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(game, x, y, 0);
			x++;
		}
		y++;
	}
}

int	draw_all(t_game *game)
{
	t_player *player;

	player = &game->player;
	move_player(player);
	clean_window(game);
	draw_square(player->x, player->y, 10, 0xFFFFFF, game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->img->mlx_img, 0, 0);
	return (0);
}
