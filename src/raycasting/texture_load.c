/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_load.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:36:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/02 13:52:01 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

void	texture_init(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		game->textures[i].img = NULL;
		game->textures[i].addr = NULL;
		game->textures[i].width = 0;
		game->textures[i].height = 0;
		game->textures[i].bpp = 0;
		game->textures[i].size_line = 0;
		game->textures[i].endian = 0;
		i++;
	}
}

int	get_texture(t_game *game, t_img *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx_ptr, path, &texture->width, &texture->height);
	if (!texture->img)
	{
		display_err("Texture load failed", path);
		texture_free(game);
		return (ERROR);
	}
	texture->addr = mlx_get_data_addr(texture->img, &texture->bpp, &texture->size_line, &texture->endian);
	texture->width = 600;
	texture->height = 600;
	return (0);
}

// Need to add parsing t_data and assign new path
int	load_texture(t_game *game)
{
	// t_data / t_texture 
	
	texture_init(game);
	if (get_texture(game, &game->textures[0], NORTH)
		|| get_texture(game, &game->textures[1], SOUTH)
		|| get_texture(game, &game->textures[2], EAST)
		|| get_texture(game, &game->textures[3], WEST))
	{
		return (ERROR);
	}
	return (SUCCESS);
}

void	texture_free(t_game *game)
{
	if (game->textures[0].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[0].img);
	if (game->textures[1].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[1].img);
	if (game->textures[2].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[2].img);
	if (game->textures[3].img)
		mlx_destroy_image(game->mlx_ptr, game->textures[3].img);
}

int	err_texture_free(t_game *game)
{
	// also need to free parsing
	if (game->map)
		free(game->map);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
	return (ERROR);
}
