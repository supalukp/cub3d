/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:13:58 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/03 13:41:49 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

#include <stdbool.h>
#include <math.h>
#include "cub3d.h"

# define WIDTH 1280
# define HEIGHT 720
# define FOV (66 * (M_PI / 180.0))

// # define NORTH "textures/north.xpm"
// # define SOUTH "textures/south.xpm"
// # define EAST "textures/east.xpm"
// # define WEST "textures/west.xpm"

# define NORTH "textures/N.xpm"
# define SOUTH "textures/S.xpm"
# define EAST "textures/E.xpm"
# define WEST "textures/W.xpm"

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
	double	angle; // base on start direction (N S W E) on radian
	bool	key_press_w;
	bool	key_press_a;
	bool	key_press_s;
	bool	key_press_d;
	bool	key_press_left;
	bool	key_press_right;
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
	double	one_unit_dist_x; // distance the ray travels to cross one grid square
	double	one_unit_dist_y;
	double	first_dist_x; // distance from player to the first grid intersection
	double	first_dist_y;
	double	total_distance; // distance from player to the wall hit
	bool	on_x_axis; // ray hit on vertical or horizontal
}	t_ray;

typedef struct s_wall
{
	double		dist_fixed_fish_eye; //corrected distance to avoid fish-eye
	int			wall_height; // wall height on screen
	int			start_point; // start of vertical pixel to draw a wall
	int			end_point; // finish point on vertical
	t_cd		wall_side; // N S W E
	double		hit_x;
	double		hit_y;
	double		hit_ratio_x;
	double		hit_ratio_y;
	int			tex_x;
	int			tex_y;
}	t_wall;

typedef struct s_game
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_img		mlx_img;
	t_ray		ray;
	t_player	player;
	t_wall		wall;
	t_img		textures[4]; // array of wall textures (N S E W)
	double		tile_size;
	double		minimap_tile_size;
	double		rotate_speed;
	double		move_speed;
	char		**map;
	int			map_width; // map dimension
	int			map_height;
}	t_game;

//delete later after merge
char	**create_map(void);
int	draw_debug(t_game *game);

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
int		load_texture(t_game *game);
void	texture_calculate(t_game *game);
void	draw_wall(t_game *game, t_wall *wall, int col);

/* rendering */
void	clean_window(t_game *game);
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
