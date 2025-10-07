/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/07 15:15:46 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720

typedef struct s_img
{
    void    *mlx_img;
    char    *addr;
    int     bpp;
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

/* keypress*/
int handle_input(int keysym, t_data *data);

/* rendering */
void put_pixel(t_data *data, int x, int y, int color);
void draw_square(int x, int y, int size, int color, t_data *data);

/* free */
void free_data(t_data *data);

#endif
