/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 18:00:31 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/07 11:11:53 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void put_pixel(t_data *data, int x, int y, int color)
{
    char    *pixel;
    
    if (x < 0 || y < 0 || x >= WIN_WIDTH || y >= WIN_HEIGHT)
        return ;
    pixel = data->img->addr + (y * data->img->line_len + x * (data->img->bpp / 8));
    *(unsigned int *)pixel = color;
}

void draw_square(int x, int y, int size, int color, t_data *data)
{
    int i;
    int j;

    i = 0;
    while (i < size)
    {
        j = 0;
        while (j < size)
        {
            put_pixel(data, x + i, y + j, color);
            j++;
        }
        i++;
    }
}
