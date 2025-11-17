/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:49:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 18:05:40 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <mlx.h>
# include "../libft/libft.h"
# include <stdbool.h>

# define SUCCESS 0
# define ERROR -1

typedef struct s_map
{
	char	**array;
	int		width;
	int		height;
}	t_map;

typedef struct s_texture
{
	char	*north;
	char	*south;
	char	*west;
	char	*east;
	char	*door_closed;
	char	*door_opened;
}	t_texture;

typedef struct s_color
{
	int		r;
	int		g;
	int		b;
}	t_color; //color conv: int color = (r << 16) | (g << 8) | b;

typedef struct s_pos
{
	int		x;
	int		y;
	// int		z;
}	t_pos; //2D position

typedef enum e_side
{
	N,
	E,
	S,
	W,
	D,
	d,
}	t_side; //cardinal direction

typedef struct s_data
{
	t_map		map;
	t_texture	t;
	t_color		f; //floor
	t_color		c; //ceiling
	t_pos		p; //player
	t_side		d; //cardinal direction
	bool		door;
}	t_data;

/*UTILS*/
void			*ft_realloc_char(void *ptr, size_t old_size, size_t new_size);
int				ft_strcmp(const char *s1, const char *s2);
unsigned int	rgb_to_hex(t_color c);
bool			is_closed_door(char c);
bool			is_opened_door(char c);

/*DISPLAY*/
void			display_array(char **array);
int				display_map_error(char **map, char *error);
int				display_err(char *error, char *id);
void			display_string(char *id, char *s);
void			display_data(t_data *data);

/*CLEAN*/
void			clean_array(char **array);
void			clean_textures(t_texture *t);
int				clean_and_return(char **array, t_texture *t, int ret);

#endif
