/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/27 13:39:12 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int	main(void)
{
	t_game	game;

	game_init(&game);
	mlx_hook(game.win_ptr, 17, 0, ft_close, &game);
	mlx_hook(game.win_ptr, 2, 1L<<0, key_press, &game);
	mlx_hook(game.win_ptr, 3, 1L<<1, key_release, &game);
	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
	mlx_loop(game.mlx_ptr);
	free_data(&game);
	return (0);
}
