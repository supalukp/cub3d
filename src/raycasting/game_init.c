/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:57:13 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/28 17:52:39 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

static double	calculate_tile_size(int map_width, int map_height)
{
	double	tile_size_x;
	double	tile_size_y;

	tile_size_x = WIDTH / map_width;
	tile_size_y = HEIGHT / map_height;

	if (tile_size_x < tile_size_y)
		return (tile_size_x);
	return (tile_size_y);
}

void	game_init(t_game *game)
{
	game->map = create_map();
	game->map_width = 15;
	game->map_height = 10;
	game->tile_size = calculate_tile_size(15, 10);
	game->minimap_tile_size = game->tile_size / 3;
	game->move_speed = game->tile_size * 0.03;
	game->rotate_speed = M_PI / 180;
	player_init(game);
	game->mlx_ptr = mlx_init();
	// game->win_ptr = mlx_new_window(game->mlx_ptr, WIDTH, HEIGHT, "cub3D");
	// game->img.mlx_img = mlx_new_image(game->mlx_ptr, WIDTH, HEIGHT);
	// game->img.addr = mlx_get_data_addr(game->img.mlx_img, &game->img.bpp, &game->img.size_line, &game->img.endian);
	// mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->img.mlx_img, 0, 0);
}

int	open_window(t_game *game)
{
	game->win_ptr = mlx_new_window(game->mlx_ptr, WIDTH, HEIGHT, "cub3D");
	if (!game->win_ptr)
		return (ERROR);
	game->mlx_img.img = mlx_new_image(game->mlx_p+tr, WIDTH, HEIGHT);
	game->mlx_img.addr = mlx_get_data_addr(game->mlx_img.img, &game->mlx_img.bpp, &game->mlx_img.size_line, &game->mlx_img.endian);
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, game->mlx_img.img, 0, 0);
	game->mlx_img.width = WIDTH;
	game->mlx_img.height = HEIGHT;
	return (SUCCESS);
}
