/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:57:50 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 13:43:49 by spunyapr         ###   ########.fr       */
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

void	texture_free(t_game *game)
{
	if (game->textures[N].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[N].img);
	if (game->textures[E].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[E].img);
	if (game->textures[S].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[S].img);
	if (game->textures[W].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[W].img);
	if (game->textures[4].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[4].img);
	if (game->textures[5].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[5].img);
	if (game->sprite.img.img)
		mlx_destroy_image(game->mlx_ptr, game->sprite.img.img);
	if (game->minimap_bg.img)
		mlx_destroy_image(game->mlx_ptr, game->minimap_bg.img);
}

int	texture_error_free(t_game *game)
{
	clean_array(game->data->map.array);
	clean_textures(&game->data->t);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
	return (ERROR);
}

int	mlx_error_free(t_game *game)
{
	free_game(game);
	return (1);
}
