/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:48:01 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/07 15:06:02 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

int main(void)
{
    // t_data data;
    
    // game_init(&data);
    // draw_square(WIN_WIDTH/ 2, WIN_HEIGHT / 2, 10, 0xFFFFFF, &data);
    // mlx_put_image_to_window(data.mlx_ptr, data.win_ptr, data.img->mlx_img, 0, 0);
    // mlx_key_hook(data.win_ptr, handle_input, &data);
    // mlx_loop(data.mlx_ptr);
    
    // free_data(&data);

    ft_printf("hello\n");

    int fd;
	char *next_line;
	int i;
	i = 1;
	fd = open("file.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Error opening file");
		return (1);
	}
	while (i <= 10)
	{
		next_line = get_next_line(fd);
		printf("%d = %s\n", i, next_line);
		printf("--------------------\n");
		free(next_line);
		i++;
	}
	close(fd);

    return (0);
}
