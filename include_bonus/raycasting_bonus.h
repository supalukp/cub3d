/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_bonus.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 15:57:55 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_BONUS_H
# define RAYCASTING_BONUS_H

# include <stdbool.h>
# include <math.h>
# include "cub3d_bonus.h"
# include "minimap_bonus.h"

# define WIDTH 1280
# define HEIGHT 720
# define FOV 66

typedef struct s_minimap_bonus	t_minimap_bonus;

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

typedef struct s_player
{
	double	x; // in pixel
	double	y;
	int		map_x;
	int		map_y;
	double	angle; // base on start direction (N S W E) on radian
	bool	key_press_w;
	bool	key_press_a;
	bool	key_press_s;
	bool	key_press_d;
	bool	key_press_left;
	bool	key_press_right;
	bool	mouse_click;
	int		mouse_x;
}	t_player;

typedef struct s_ray
{
	double	r_x; // ray’s current position in world space
	double	r_y;
	int		map_x; // tile coordinates in the map grid
	int		map_y;
	double	dir_x; // ray direction vector
	double	dir_y;
	int		step_x; // direction the ray moves in the grid
	int		step_y;
	double	one_unit_dist_x;
	double	one_unit_dist_y;
	double	first_dist_x; // distance from player to the first grid intersection
	double	first_dist_y;
	double	total_distance; // distance from player to the wall hit
	bool	on_x_axis; // ray hit on vertical or horizontal
}	t_ray;

typedef struct s_wall
{
	double	dist_fixed_fish_eye; //corrected distance to avoid fish-eye
	int		wall_height; // wall height on screen
	int		start_point; // start of vertical pixel to draw a wall
	int		end_point; // finish point on vertical
	t_cd	wall_side; // N S W E
	double	hit_x;
	double	hit_y;
	double	hit_frac_x;
	double	hit_frac_y;
	int		tex_x;
	int		tex_y;
}	t_wall;

typedef struct s_game
{
	void			*mlx_ptr;
	void			*win_ptr;
	t_data			*data;
	t_img			mlx_img;
	t_ray			ray;
	t_player		player;
	t_wall			wall;
	t_img			textures[4]; // array of wall textures (N S E W)
	t_minimap_bonus	minimap;
	double			tile_size;
	double			minimap_tile_size;
	double			rotate_speed;
	double			move_speed;
	double			fov_radians;
	char			**map;
	int				map_width; // map dimension
	int				map_height;
	int				floor_color;
	int				ceiling_color;
}	t_game;

/* init */
void	game_init(t_game *game, t_data *data);
void	player_init(t_game *game, t_data *data);
int		open_window(t_game *game);

/* keypress*/
void	key_manage(t_game *game);
int		key_press(int keysym, t_game *game);
int		key_release(int keysym, t_game *game);

/* mouse */
void	button_manage(t_game *game);
int		button_press(int button, int x, int y, t_game *game);
int		button_release(int button, int x, int y, t_game *game);
int		motion_notify(int x, int y, t_game *game);

/* texture */
int		load_texture(t_game *game, t_data *data);
void	texture_calculate(t_game *game);
void	draw_wall(t_game *game, t_wall *wall, int col);
int		wall_tex_limit(int value, int max);

/* movement */
void	move_player(t_player *player, t_game *game);

/* rendering */
void	clean_window(t_game *game);
void	put_pixel(t_game *game, int x, int y, int color);
int		draw_all(t_game *game);
void	draw_floor_and_ceiling(t_game *game,
			int floor_color, int ceiling_color);

/* raycasting */
void	ray_init(t_game *game, double ray_angle);
void	raycasting(t_game *game);

/* free */
void	free_data(t_game *game);
void	texture_free(t_game *game);
int		err_texture_free(t_game *game);
int		ft_close(t_game *game);

#endif
