/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:57:50 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/02 14:13:25 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int	ft_close(t_game *game)
{
	// also free parsing
	free_data(game);
	exit(0);
}

void	free_data(t_game *game)
{
	texture_free(game);
	if (game->map)
		free(game->map); // no need to free map if same pointer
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
