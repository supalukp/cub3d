/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_load.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:36:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 15:41:05 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

void	img_default(t_img *img)
{
	img->img = NULL;
	img->addr = NULL;
	img->width = 0;
	img->height = 0;
	img->bpp = 0;
	img->size_line = 0;
	img->endian = 0;
}

void	texture_init(t_game *game)
{
	int	i;

	i = 0;
	while (i < 5)
	{
		img_default(&game->textures[i]);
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
	return (0);
}

int	load_texture(t_game *game, t_data *data)
{
	texture_init(game);
	img_default(&game->minimap_bg);
	if (get_texture(game, &game->textures[N], data->t.north)
		|| get_texture(game, &game->textures[E], data->t.east)
		|| get_texture(game, &game->textures[S], data->t.south)
		|| get_texture(game, &game->textures[W], data->t.west)
		|| get_texture(game, &game->minimap_bg, BG_MINI_PATH)
		|| (data->door == true
			&& get_texture(game, &game->textures[4], data->t.door)))
	{
		return (ERROR);
	}
	return (SUCCESS);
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
	if (game->sprite.img.img)
		mlx_destroy_image(game->mlx_ptr, game->sprite.img.img);
	if (game->minimap_bg.img)
		mlx_destroy_image(game->mlx_ptr, game->minimap_bg.img);
}

int	err_texture_free(t_game *game)
{
	clean_array(game->data->map.array);
	clean_textures(&game->data->t);
	if (game->mlx_ptr)
		mlx_destroy_display(game->mlx_ptr);
	if (game->mlx_ptr)
		free(game->mlx_ptr);
	return (ERROR);
}
