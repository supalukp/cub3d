/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_load.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:36:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/28 18:03:16 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int	texture_load(t_game *game, t_xpm_img *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx_ptr, path, &texture->width, &texture->height);
	if (!texture)
	{
		texture_free(game);
		return (1);
	}
	texture->addr = mlx_get_data_addr(texture->img, &texture->bpp, &texture->size_line, &texture->endian);
}

// void	get_img_data(t_game *game)
// {
// 	t_texture_img	*texture;

// 	texture = &game->texture;
// 	texture->NO.addr = mlx_get_data_addr(texture->NO.img, &texture->NO.bpp, &texture->NO.size_line, &texture->NO.endian);
// 	texture->SO.addr = mlx_get_data_addr(texture->SO.img, &texture->SO.bpp, &texture->SO.size_line, &texture->SO.endian);
// 	texture->EA.addr = mlx_get_data_addr(texture->EA.img, &texture->EA.bpp, &texture->EA.size_line, &texture->EA.endian);
// 	texture->WE.addr = mlx_get_data_addr(texture->WE.img, &texture->WE.bpp, &texture->WE.size_line, &texture->WE.endian);
// }

// int	texture_load(t_game *game)
// {
// 	t_texture_img	*texture;

// 	texture = &game->texture;
// 	texture->NO.img = mlx_xpm_file_to_image(game->mlx_ptr, NORTH, &(texture->NO.width), &(texture->NO.height));
// 	texture->SO.img = mlx_xpm_file_to_image(game->mlx_ptr, SOUTH, &(texture->SO.width), &(texture->SO.height));
// 	texture->EA.img = mlx_xpm_file_to_image(game->mlx_ptr, EAST, &(texture->EA.width), &(texture->EA.height));
// 	texture->WE.img = mlx_xpm_file_to_image(game->mlx_ptr, WEST, &(texture->WE.width), &(texture->WE.height));
// 	if (!texture->NO.img || !texture->SO.img || !texture->EA.img || !texture->WE.img)
// 	{
// 		texture_free(game);
// 		return (1);
// 	}
// 	get_img_data(game);
// 	return (0);
// }

// void	texture_free(t_game *game)
// {
// 	t_texture_img	*texture;

// 	texture = &game->texture;
// 	if (texture->NO.img)
// 		mlx_destroy_image(game->mlx_ptr, texture->NO.img);
// 	if (texture->SO.img)
// 		mlx_destroy_image(game->mlx_ptr, texture->SO.img);
// 	if (texture->EA.img)
// 		mlx_destroy_image(game->mlx_ptr, texture->EA.img);
// 	if (texture->WE.img)
// 		mlx_destroy_image(game->mlx_ptr, texture->WE.img);
// }

// int	err_texture_free(t_game *game)
// {
// 	if (game->map)
// 		free(game->map);
// 	if (game->mlx_ptr)
// 		mlx_destroy_display(game->mlx_ptr);
// 	if (game->mlx_ptr)
// 		free(game->mlx_ptr);
// 	display_err("Texture load failed", NULL);
// 	return (ERROR);
// }
