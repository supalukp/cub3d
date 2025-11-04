/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/04 11:30:14 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "parsing.h"
#include "raycasting.h"

int	main(int argc, char **argv)
{
	t_data	data;
	t_game	game;

	ft_memset(&data, 0, sizeof(data));
	if (parser(argc, argv, &data) == ERROR)
		return (1);
	display_data(&data);
	clean_array(data.map.array);
	clean_textures(&data.t);
	ft_memset(&game, 0, sizeof(game));
	game_init(&game);
	if (load_texture(&game))
		return (err_texture_free(&game));
	open_window(&game);
	event_manage(&game);
	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
	// debug
	// mlx_loop_hook(game.mlx_ptr, draw_debug, &game);
	mlx_loop(game.mlx_ptr);
	free_data(&game);
	return (SUCCESS);
}
