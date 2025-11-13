/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/12 14:13:21 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "parsing_bonus.h"
#include "raycasting_bonus.h"

int	main(int argc, char **argv)
{
	t_data	data;
	t_game	game;

	ft_memset(&data, 0, sizeof(data));
	if (parser(argc, argv, &data) == ERROR)
		return (1);
	ft_memset(&game, 0, sizeof(game));
	game_init(&game, &data);
	if (load_texture(&game, &data) || sprite_init(&game))
		return (err_texture_free(&game));
	open_window(&game);
	event_manage(&game);
	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
	mlx_loop(game.mlx_ptr);
	// display_data(&data);
	free_game(&game);
	return (SUCCESS);
}
