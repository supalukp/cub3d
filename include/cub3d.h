/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:49:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 12:00:23 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/* ************************************************************************** */
/* ***************************EXTERNAL LIBRARIES***************************** */
/* ************************************************************************** */

# include <mlx.h>
# include "../libft/libft.h"

# include <stdio.h>
# include <stdlib.h>
# include <mlx.h>
# include <math.h>

typedef struct	s_map
{
	char **array;
	size_t x;
	size_t y;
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

typedef enum e_cd
{
	N,
	E,
	S,
	W,
}	t_cd; //cardinal direction

typedef struct	s_data
{
	t_map		map;
	t_texture	t;
	t_color		f; //floor
	t_color		c; //ceiling
	t_pos		p; //player
	t_cd		d; //cardinal direction
}	t_data;

#endif
