/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:00:31 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/21 17:09:18 by spunyapr         ###   ########.fr       */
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
	index = y * game->img.size_line + x * game->img.bpp / 8;
	game->img.addr[index] = color & 0xFF;
	game->img.addr[index + 1] = (color >> 8) & 0xFF;
	game->img.addr[index + 2] = (color >> 16) & 0xFF;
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

void	draw_square_from_center(int x, int y, int size, int color, t_game *game)
{
	// int	i;
	// int	j;
	int	start_y = y - (size / 2);
	int	start_x = x - (size / 2);
	int	end_y = start_y + size;
	int	end_x = start_x + size;

	y = start_y;
	while (y < end_y)
	{
		x = start_x;
		while (x < end_x)
		{
			put_pixel(game, x, y, color);
			x++;
		}
		y++;
	}
}

void	draw_line(t_game *game, int line_len, int color)
{
	double	x;
	double	y;
	int	start_y;
	int	start_x;
	int	step = 0;

	start_y = game->player.y;
	start_x = game->player.x;
	y = start_y;
	x = start_x;
	while (step < line_len)
	{
		put_pixel(game, (int)x, (int)y, color);
		x += cos(game->player.angle);
		y -= sin(game->player.angle);
		step++;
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

void	draw_map(t_game *game)
{
	char	**map;
	int		color;
	int		x;
	int		y;

	map = game->map;
	color = 0x0000FF;
	y = 0;
	while (map[y])
	{
		x = 0;
		while(map[y][x])
		{
			if (map[y][x] == '1')
				draw_square(x * game->tile_size, y *game->tile_size, game->tile_size, color, game);
			x++;
		}
		y++;
	}
}

int	draw_all(t_game *game)
{
	t_player *player;

	player = &game->player;
	move_player(player, game);
	clean_window(game);
	raycasting_2D(game);
	// draw_line(game, 100, 0xFF0000);
	draw_map(game);
	draw_square_from_center(player->x, player->y, 10, 0xFFFFFF, game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->img.mlx_img, 0, 0);
	return (0);
}
