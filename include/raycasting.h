/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/28 18:02:09 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

#include <stdbool.h>
#include "cub3d.h"

# define WIDTH 1280
# define HEIGHT 720
# define FOV (66 * (M_PI / 180.0))

# define NORTH "textures/north.xpm"
# define SOUTH "textures/south.xpm"
# define EAST "textures/east.xpm"
# define WEST "textures/west.xpm"

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		size_line;
	int		endian;
	int		width;
	int		height;
}	t_img;

// typedef struct s_xpm_img
// {
// 	void	*img;
// 	char	*addr;
// 	int		bpp;
// 	int		size_line;
// 	int		endian;
// }	t_xpm_img;

// typedef struct s_texture_img
// {
// 	t_xpm_img	NO;
// 	t_xpm_img	SO;
// 	t_xpm_img	WE;
// 	t_xpm_img	EA;

// }	t_texture_img;

typedef struct s_player
{
	double	x;
	double	y;
	double	angle;
	bool	key_press_w;
	bool	key_press_a;
	bool	key_press_s;
	bool	key_press_d;
	bool	key_press_left;
	bool	key_press_right;
}	t_player;

typedef struct s_ray
{
	double	r_x;
	double	r_y;
	int		map_x;
	int		map_y;
	double	dir_x;
	double	dir_y;
	int		step_x;
	int		step_y;
	double	one_unit_dist_x;
	double	one_unit_dist_y;
	double	first_dist_x;
	double	first_dist_y;
	double	total_distance;
	bool	on_x_axis;
	int		wall_side;
}	t_ray;

typedef struct s_wall
{
	double	dist_fixed_fish_eye;
	int		wall_height;
	int		start_point;
	int		end_point;
}	t_wall;

typedef struct s_game
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_img		mlx_img;
	t_ray		ray;
	t_player	player;
	t_wall		wall;
	t_img		textures[4];
	double		tile_size;
	double		minimap_tile_size;
	double		rotate_speed;
	double		move_speed;
	char		**map;
	int			map_width;
	int			map_height;
}	t_game;

char	**create_map(void);

/* init */
void	game_init(t_game *game);
void	player_init(t_game *game);
int		open_window(t_game *game);

/* keypress*/
void	event_manage(t_game *game);
int		key_press(int keysym, t_game *game);
int		key_release(int keysym, t_game *game);
void	move_player(t_player *player, t_game *game);

/* texture */
int		texture_load(t_game *game);

/* rendering */
void	put_pixel(t_game *game, int x, int y, int color);
void	draw_square(int x, int y, int size, int color, t_game *game);
void	draw_square_from_center(int x, int y, int size, int color, t_game *game);
void	draw_line(t_game *game, int line_len, int color);
int		draw_all(t_game *game);
void	draw_floor_and_ceiling(t_game *game, int floor_color, int ceiling_color);

/* raycasting */
void	ray_init(t_game *game, double ray_angle);
void	print_ray_data(t_ray *ray);
void	raycasting(t_game *game);
void	draw_line_ray(t_game *game, t_ray *ray, int line_len, int color);

/* free */
void	free_data(t_game *game);
void	texture_free(t_game *game);
int		err_texture_free(t_game *game);
int		ft_close(t_game *game);

#endif
