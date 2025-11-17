/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 13:34:48 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# include <stdbool.h>
# include <math.h>
# include "cub3d.h"

# define WIDTH 1280
# define HEIGHT 720
# define FOV 66
# define KEY_S 115
# define KEY_W 119
# define KEY_A 97
# define KEY_D 100
# define KEY_RIGHT 65363
# define KEY_LEFT 65361
# define KEY_ESC 65307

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
}	t_ray;

typedef struct s_wall
{
	double		dist_fixed_fish_eye;
	int			wall_height;
	int			start_point;
	int			end_point;
	t_cd		wall_side;
	double		hit_x;
	double		hit_y;
	double		hit_frac_x;
	double		hit_frac_y;
	int			tex_x;
	int			tex_y;
}	t_wall;

typedef struct s_game
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_data		*data;
	t_img		mlx_img;
	t_ray		ray;
	t_player	player;
	t_wall		wall;
	t_img		textures[4];
	double		tile_size;
	double		minimap_tile_size;
	double		rotate_speed;
	double		move_speed;
	double		fov_radians;
	char		**map;
	int			map_width;
	int			map_height;
	int			floor_color;
	int			ceiling_color;
}	t_game;

/* init */
int		game_init(t_game *game, t_data *data);
void	player_init(t_game *game, t_data *data);
int		open_window(t_game *game);

/* keypress*/
void	event_manage(t_game *game);
int		key_press(int keysym, t_game *game);
int		key_release(int keysym, t_game *game);
void	move_player(t_player *player, t_game *game);

/* texture */
int		load_texture(t_game *game, t_data *data);
void	texture_calculate(t_game *game);
void	draw_wall(t_game *game, t_wall *wall, int col);
int		wall_tex_limit(int value, int max);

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
int		texture_error_free(t_game *game);
int		ft_close(t_game *game);
int		mlx_error_free(t_game *game);

#endif
