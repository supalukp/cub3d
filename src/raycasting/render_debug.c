/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_debug.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:57:29 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/30 11:01:24 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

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

int	draw_debug(t_game *game)
{
	t_player *player;

	player = &game->player;
	move_player(player, game);
	clean_window(game);
	draw_big_map(game);
	raycasting(game);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->mlx_img.img, 0, 0);
	return (0);
}
