/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/14 11:28:34 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

#include <stdbool.h>

#include "cub3d.h"

# define WIDTH 1280
# define HEIGHT 720

# define W 119
# define A 97
# define S 115
# define D 100

typedef struct s_img
{
	void	*mlx_img;
	char	*addr;
	int		bpp;
	int		size_line;
	int		endian;
}	t_img;

typedef struct s_player
{
	double	x;
	double	y;
	bool	key_press_w;
	bool	key_press_a;
	bool	key_press_s;
	bool	key_press_d;
}	t_player;

typedef struct s_ray
{
	double	start_angle;
	double	dif_angle;
	double	delta_x;
	double	delta_y;
}	t_ray;

typedef struct s_game
{
	void	*mlx_ptr;
	void	*win_ptr;

	t_img	*img;
	t_ray	*ray;
	t_player	player;
	float	tile_size;
	double	rotate_speed;
	double	move_speed;

}	t_game;

/* init */
void	game_init(t_game *game);
void	player_init(t_player *player);

/* keypress*/
int		handle_input(int keysym, t_game *game);
int	key_press(int keycode, t_game *game);
int	key_release(int keycode, t_game *game);
void	move_player(t_player *player);

/* rendering */
void	put_pixel(t_game *game, int x, int y, int color);
void	draw_square(int x, int y, int size, int color, t_game *game);
int	draw_all(t_game *game);

/* free */
void	free_data(t_game *game);

#endif
