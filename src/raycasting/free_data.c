/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:57:50 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/09 08:56:40 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_data(t_game *game)
{
	if (game->img->mlx_img)
		mlx_destroy_image(game->mlx_ptr, game->img->mlx_img);
	if (game->mlx_ptr)
		mlx_loop_end(game->mlx_ptr);
	if (game->win_ptr)
		mlx_destroy_window(game->mlx_ptr, game->win_ptr);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->img)
		free(game->img);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
}
