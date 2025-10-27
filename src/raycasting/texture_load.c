/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_load.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:36:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/27 17:39:37 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

// I have to take t_data and put path to the function
int	texture_load(t_game *game)
{
	t_texture_img	*texture;

	texture = &game->texture;
	texture->NO.img = mlx_xpm_file_to_image(game->mlx_ptr, NORTH, &(texture->NO.width), &(texture->NO.height));
	texture->SO.img = mlx_xpm_file_to_image(game->mlx_ptr, SOUTH, &(texture->SO.width), &(texture->SO.height));
	texture->EA.img = mlx_xpm_file_to_image(game->mlx_ptr, EAST, &(texture->EA.width), &(texture->EA.height));
	texture->WE.img = mlx_xpm_file_to_image(game->mlx_ptr, WEST, &(texture->WE.width), &(texture->WE.height));
	if (!texture->NO.img || !texture->SO.img || !texture->EA.img || !texture->WE.img)
	{
		texture_free(game);
		return (1);
	}
	return (0);
}

void	texture_free(t_game *game)
{
	t_texture_img	*texture;

	texture = &game->texture;
	if (texture->NO.img)
		mlx_destroy_image(game->mlx_ptr, texture->NO.img);
	if (texture->SO.img)
		mlx_destroy_image(game->mlx_ptr, texture->SO.img);
	if (texture->EA.img)
		mlx_destroy_image(game->mlx_ptr, texture->EA.img);
	if (texture->WE.img)
		mlx_destroy_image(game->mlx_ptr, texture->WE.img);
}

int	err_texture_free(t_game *game)
{
	if (game->map)
		free(game->map);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
	display_err("Texture load failed", NULL);
	return (ERROR);
}
