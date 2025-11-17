/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_bonus.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 14:25:05 by spunyapr         ###   ########.fr       */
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
# define TORCH_PATH "./textures/dg_torch_bg.xpm"
# define SPRITE_BG 0xFF00FF
# define KEY_S 115
# define KEY_W 119
# define KEY_A 97
# define KEY_D 100
# define KEY_O 111
# define KEY_RIGHT 65363
# define KEY_LEFT 65361
# define KEY_ESC 65307

typedef struct s_minimap_bonus	t_minimap_bonus;
typedef struct s_sprites_bonus	t_sprites_bonus;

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
	bool	key_press_o;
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
	t_side	wall_side; // N S W E D d
	int		door;
	double	hit_x;
	double	hit_y;
	double	hit_frac_x;
	double	hit_frac_y;
	int		tex_x;
	int		tex_y;
}	t_wall;

typedef struct s_sprites_bonus
{
	int		total_frames;
	int		frame_width;
	int		frame_height;
	int		current_frame;
	long	last_time_frame;
	int		current_x;
	int		current_y;
	t_img	img;
}	t_sprites_bonus;

typedef struct s_game
{
	void			*mlx_ptr;
	void			*win_ptr;
	t_data			*data;
	t_img			mlx_img;
	t_ray			ray;
	t_player		player;
	t_wall			wall;
	t_img			textures[6]; // array of wall textures (N S E W D)
	t_minimap_bonus	minimap;
	t_sprites_bonus	sprite;
	t_img			minimap_bg;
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
int				game_init(t_game *game, t_data *data);
void			player_init(t_game *game, t_data *data);
int				open_window(t_game *game);

/* keypress*/
void			key_manage(t_game *game);
int				key_press(int keysym, t_game *game);
int				key_release(int keysym, t_game *game);

/* mouse */
void			button_manage(t_game *game);
int				button_press(int button, int x, int y, t_game *game);
int				button_release(int button, int x, int y, t_game *game);
int				motion_notify(int x, int y, t_game *game);

/* texture */
void			img_default(t_img *img);
int				load_texture(t_game *game, t_data *data);
void			texture_calculate(t_game *game);
void			draw_wall(t_game *game, t_wall *wall, int col, double factor);
int				wall_tex_limit(int value, int max);
unsigned int	get_texture_color(t_img *texture, int x, int y);

/* movement */
void			move_player(t_player *player, t_game *game);

/*doors*/
void			manage_door(t_game *game);

/* texture */
void			img_default(t_img *img);
int				load_texture(t_game *game, t_data *data);
void			texture_calculate(t_game *game);
void			draw_wall(t_game *game, t_wall *wall, int col, double factor);
int				wall_tex_limit(int value, int max);
unsigned int	get_texture_color(t_img *texture, int x, int y);
void			set_wall_direction(t_game *game);
void			set_door_texture(t_wall *wall);

/* movement */
void			move_player(t_player *player, t_game *game);
bool			is_moveable_tile(t_game *game, int x, int y);
bool			is_inside_door(t_game *game, int tile_x, int tile_y);

/* rendering */
void			clean_window(t_game *game);
void			put_pixel(t_game *game, int x, int y, int color);
int				draw_all(t_game *game);
void			draw_floor_and_ceiling(t_game *game,
					int floor_color, int ceiling_color);

/* raycasting */
void			ray_init(t_game *game, double ray_angle);
void			raycasting(t_game *game);
void			calculate_lenght_to_wall(t_game *game);

/* sprite */
long			get_current_time(void);
int				sprite_init(t_game *game);
void			update_frames(t_game *game, long duration);
void			draw_torch(t_game *game);

/* shadow */
double			calculate_brightness_factor(double distance_to_wall,
					double max_distance);
t_color			convert_to_rgb(unsigned int hex_color);
unsigned int	color_with_shadow(unsigned int tex_hex,
					unsigned int shadow_hex, double factor);

/* free */
void			free_game(t_game *game);
void			texture_free(t_game *game);
int				texture_error_free(t_game *game);
int				ft_close(t_game *game);
int				mlx_error_free(t_game *game);

#endif
