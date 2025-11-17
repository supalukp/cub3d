/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 13:35:01 by spunyapr         ###   ########.fr       */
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
	ft_memset(&game, 0, sizeof(game));
	if (game_init(&game, &data))
		return (mlx_error_free(&game));
	if (load_texture(&game, &data))
		return (texture_error_free(&game));
	if (open_window(&game))
		return (mlx_error_free(&game));
	event_manage(&game);
	mlx_loop_hook(game.mlx_ptr, draw_all, &game);
	mlx_loop(game.mlx_ptr);
	free_data(&game);
	return (SUCCESS);
}
