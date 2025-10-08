/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:49:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/08 15:56:24 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include <mlx.h>
#include "../libft/libft.h"

typedef struct	s_map
{
	char **array;
	size_t line;
	size_t col;
}	t_map;

typedef struct s_texture
{
	char	*NO;
	char	*SO;
	char	*WE;
	char	*EA;
} t_texture;

typedef struct	s_color
{
	int r;
	int g;
	int b;
}	t_color; //color conv: int color = (r << 16) | (g << 8) | b;

typedef struct s_pos
{
	int x;
	int y;
	// int z;
}	t_pos; //2D position

typedef struct	s_data
{
	t_map		map;
	t_texture	t;
	t_color		f; //floor
	t_color		c; //ceiling
	t_pos		p; //player
	char		ortt; //orientation
}	t_data;

/*PARSING*/
int parser(int argc, char **argv);

/*UTILS*/
void	display_array(char **res);

/*CLEAN*/
void	clean_array(char **res);

#endif
