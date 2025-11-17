/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_load.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:36:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 13:59:06 by spunyapr         ###   ########.fr       */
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
	texture->img = mlx_xpm_file_to_image(game->mlx_ptr, path,
			&texture->width, &texture->height);
	if (!texture->img)
	{
		display_err("Texture load failed", path);
		texture_free(game);
		return (ERROR);
	}
	texture->addr = mlx_get_data_addr(texture->img, &texture->bpp,
			&texture->size_line, &texture->endian);
	texture->width = 600;
	texture->height = 600;
	return (0);
}

int	load_texture(t_game *game, t_data *data)
{
	texture_init(game);
	if (get_texture(game, &game->textures[N], data->t.north)
		|| get_texture(game, &game->textures[E], data->t.east)
		|| get_texture(game, &game->textures[S], data->t.south)
		|| get_texture(game, &game->textures[W], data->t.west))
	{
		return (ERROR);
	}
	return (SUCCESS);
}
