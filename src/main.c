/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/04 12:37:00 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "parsing.h"
#include "raycasting.h"

// int	main(int argc, char **argv)
// {
// 	t_data	data;
//   t_game	game;

// 	if (parser(argc, argv, &data) == ERROR)
// 		return (1);
// 	display_data(&data);
// 	clean_array(data.map.array);
// 	clean_textures(&data.t);
// 	ft_memset(&game, 0, sizeof(game));
// 	game_init(&game);
// 	if (load_texture(&game))
// 		return (err_texture_free(&game));
// 	open_window(&game);
// 	event_manage(&game);
// 	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
// 	// debug
// 	// mlx_loop_hook(game.mlx_ptr, draw_debug, &game);
// 	mlx_loop(game.mlx_ptr);
// 	free_data(&game);
// 	return (SUCCESS);
// }


int	main(int argc, char **argv)
{
	// t_data	data;
	t_game	game;


	(void)argc;
	(void)argv;

	ft_memset(&game, 0, sizeof(game));

	// parsing
	// if (parser(argc, argv, &data) == ERROR)
	// 	return (1);
	// display_data(&data);

	// game init
	game_init(&game);
	if (load_texture(&game))
		return (err_texture_free(&game));
	open_window(&game);
	event_manage(&game);
	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
	mlx_loop(game.mlx_ptr);

	// clean
	// clean_array(data.map.array);
	// clean_textures(&data.t);
	free_data(&game);

	return (SUCCESS);
}

// FIXED LINK WITH PARSING
// int	main(int argc, char **argv)
// {
// 	t_data	data;
// 	t_game	game;

// 	ft_memset(&game, 0, sizeof(game));
// 	ft_memset(&data, 0, sizeof(data));
// 	if (parser(argc, argv, &data) == ERROR)
// 		return (1);
// 	game_init(&game, &data);
// 	if (load_texture(&game, &data))
// 		return (err_texture_free(&game, &data));
// 	open_window(&game);
// 	event_manage(&game);
// 	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
// 	mlx_loop(game.mlx_ptr);
// 	free_data(&game, &data);

// 	return (SUCCESS);
// }
