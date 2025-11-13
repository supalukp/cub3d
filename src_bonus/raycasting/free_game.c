/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:57:50 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/10 18:30:23 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

int	ft_close(t_game *game)
{
	free_game(game);
	exit(0);
}

void	free_game(t_game *game)
{
	clean_array(game->data->map.array);
	clean_textures(&game->data->t);
	texture_free(game);
	if (game->mlx_img.img)
		mlx_destroy_image(game->mlx_ptr, game->mlx_img.img);
	if (game->mlx_ptr)
		mlx_loop_end(game->mlx_ptr);
	if (game->win_ptr)
		mlx_destroy_window(game->mlx_ptr, game->win_ptr);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
}
