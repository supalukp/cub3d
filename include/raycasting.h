/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:49:33 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/02 18:00:09 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_CASTING_H
#define RAY_CASTING_H

#include <stdio.h>
#include <stdlib.h>
#include <mlx.h>
#include <math.h>
#include <X11/keysym.h>
#include "../libft/libft.h"

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720

typedef struct s_img
{
    void    *mlx_img;
    char	*addr;
    int		bpp;
    int		line_len;
    int		endian;
} t_img;

typedef struct s_data 
{
    void *mlx_ptr;
    void *win_ptr;

    t_img *img;
    
} t_data;

/* init */
void game_init(t_data *data);

int handle_input(int keysym, t_data *data);

/* free */
void free_data(t_data *data);

#endif
