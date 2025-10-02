/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/02 17:59:30 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int main(void)
{
    t_data data;
    
    game_init(&data);
    draw_square(WIN_WIDTH/ 2, WIN_HEIGHT / 2, 10, 0xFFFFFF, &data);
    mlx_put_image_to_window(data.mlx_ptr, data.win_ptr, data.img->mlx_img, 0, 0);
    mlx_key_hook(data.win_ptr, handle_input, &data);
    mlx_loop(data.mlx_ptr);
    
    free_data(&data);
    return (0);
}
