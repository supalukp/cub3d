/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:00:31 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/28 17:50:20 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

void	put_pixel(t_game *game, int x, int y, int color)
{
	int	index;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	index = y * game->mlx_img.size_line + x * game->mlx_img.bpp / 8;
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

void	draw_square_from_center(int x, int y, int size, int color, t_game *game)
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
	double	start_y;
	double	start_x;
	int	step;

	step = 0;
	start_y = game->player.y / game->tile_size * game->minimap_tile_size;
	start_x = game->player.x / game->tile_size * game->minimap_tile_size;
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
	int		x;
	int		y;

	map = game->map;
	y = 0;
	while (map[y])
	{
		x = 0;
		while(map[y][x])
		{
			if (map[y][x] == '1')
				draw_square(x * game->minimap_tile_size, y *game->minimap_tile_size, game->minimap_tile_size, 0xFEB1B5, game);
			else
				draw_square(x * game->minimap_tile_size, y *game->minimap_tile_size, game->minimap_tile_size, 0x000000, game);
			x++;
		}
		y++;
	}
}

void	draw_big_map(t_game *game)
{
	char	**map;
	int		x;
	int		y;

	map = game->map;
	y = 0;
	while (map[y])
	{
		x = 0;
		while(map[y][x])
		{
			if (map[y][x] == '1')
				draw_square(x * game->tile_size, y *game->tile_size, game->tile_size, 0xFF0000, game);
			else
				draw_square(x * game->tile_size, y *game->tile_size, game->tile_size, 0x000000, game);
			x++;
		}
		y++;
	}
}

void	draw_line_ray(t_game *game, t_ray *ray, int line_len, int color)
{
    double x;
    double y;
    int step ;

	x = game->player.x;
	y = game->player.y;
	step = 0;
    while (step < line_len)
    {
        put_pixel(game, (int)x, (int)y, color);
        x += ray->dir_x;
        y += ray->dir_y;
        step++;
    }
}

void	draw_minimap(t_game *game)
{
	draw_map(game);
	draw_square_from_center(game->player.x / game->tile_size * game->minimap_tile_size,game->player.y / game->tile_size *game->minimap_tile_size, 5, 0xFF0000, game);
	draw_line(game, 20 , 0xFF0000);
}

void	draw_floor_and_ceiling(t_game *game, int floor_color, int ceiling_color)
{
	int	y;
	int x;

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
	t_player *player;

	player = &game->player;
	move_player(player, game);
	clean_window(game);
	draw_floor_and_ceiling(game, 0xFFFFFF, 0x000000);
	raycasting(game);
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->mlx_img.img, 0, 0);
	return (0);
}
