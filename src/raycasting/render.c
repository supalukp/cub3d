/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:00:31 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/04 13:31:42 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

void	put_pixel(t_game *game, int x, int y, int color)
{
	unsigned int	index;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	index = y * game->mlx_img.size_line + x * (game->mlx_img.bpp / 8);
	game->mlx_img.addr[index] = color & 0xFF;
	game->mlx_img.addr[index + 1] = (color >> 8) & 0xFF;
	game->mlx_img.addr[index + 2] = (color >> 16) & 0xFF;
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
	int	x;
	int	y;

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

void	draw_floor_and_ceiling(t_game *game, int floor_color, int ceiling_color)
{
	int	y;
	int	x;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				put_pixel(game, x, y, ceiling_color);
			else
				put_pixel(game, x, y, floor_color);
			x++;
		}
		y++;
	}
}

int	draw_all(t_game *game)
{
	t_player	*player;

	player = &game->player;
	move_player(player, game);
	clean_window(game);
	draw_floor_and_ceiling(game, game->floor_color, game->ceiling_color);
	raycasting(game);
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->mlx_img.img, 0, 0);
	return (0);
}

// int	draw_all(t_game *game)
// {
// 	t_player *player;

// 	player = &game->player;
// 	move_player(player, game);
// 	clean_window(game);
// 	draw_floor_and_ceiling(game, game->floor_color, game->ceiling_color);
// 	raycasting(game);
// 	draw_minimap(game);
// 	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->mlx_img.img, 0, 0);
// 	return (0);
// }
