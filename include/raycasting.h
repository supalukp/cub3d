/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/15 15:49:16 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

#include <stdbool.h>

#include "cub3d.h"

# define WIDTH 1280
# define HEIGHT 720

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
	double	angle; // direction

	bool	key_press_w;
	bool	key_press_a;
	bool	key_press_s;
	bool	key_press_d;
	bool	key_press_left;
	bool	key_press_right;
}	t_player;

typedef struct s_ray
{
	double	start_angle;
	double	dif_angle;
	double	delta_x;
	double	delta_y;
	int		map_x;
	int		map_y;
	double	one_unit_x;
	double	one_unit_y;
	int		dir_x;
	int		dir_y;

}	t_ray;

typedef struct s_game
{
	void	*mlx_ptr;
	void	*win_ptr;

	t_img	*img;
	t_ray	*ray;
	t_player	player;
	double	tile_size;
	double	rotate_speed;
	double	move_speed;

	char **map;

}	t_game;


char	**create_map(void);

/* init */
void	game_init(t_game *game);
void	player_init(t_player *player);

/* keypress*/
int		key_press(int keysym, t_game *game);
int		key_release(int keysym, t_game *game);
void	move_player(t_player *player, t_game *game);

/* rendering */
void	put_pixel(t_game *game, int x, int y, int color);
void	draw_square(int x, int y, int size, int color, t_game *game);
void	draw_square_from_center(int x, int y, int size, int color, t_game *game);
void	draw_line(t_game *game, int line_len, int color);
int		draw_all(t_game *game);

/* free */
void	free_data(t_game *game);

#endif
