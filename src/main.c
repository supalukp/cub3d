/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/09 09:00:07 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(void)
{
	t_game	game;

	game_init(&game);
	draw_square(WIN_WIDTH / 2, WIN_HEIGHT / 2, 10, 0xFFFFFF, &game);
	mlx_put_image_to_window(game.mlx_ptr, game.win_ptr, \
		game.img->mlx_img, 0, 0);
	mlx_key_hook(game.win_ptr, handle_input, &game);
	mlx_loop(game.mlx_ptr);
	free_data(&game);
	return (0);
}
