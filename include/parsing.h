/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/28 17:06:53 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "cub3d.h"
# include <stdbool.h>

/*ERRORS*/
# define NO_MAP "map does not exist"
# define MAP_TOO_SMALL "map is too small"
# define WALL_ERROR "map must be surrounded by walls"
# define NEWLINES_IN_MAP "newlines inside or after the map"
# define MAP_CHAR_ERROR "map can contain N, E, S, W, 1, 0, space" // D in bonus

# define NO_PATH "no path found"
# define PATH_ALLOC_ERROR "path allocation failed"
# define PATH_REALLOC_ERROR "path reallocation failed"
# define DOUBLE_PATH_ERROR "multiple paths given for the same identifier"
# define INVALID_PATH "invalid path"
# define PATH_SPACE_ERROR "missing space between identifier and path"

# define COLOR_SPACE_ERROR "missing space between identifier and values"
# define NO_COLOR "no color found"
# define COLOR_NB_ERROR "each three color values must be between 0 and 255"
# define COLOR_VALUE_ERROR "too many values. Each color is composed of only \
three values: red, green and blue."
# define COLOR_MISSING "missing value(s). Each color is composed of three\
 values: red, green and blue."
# define COLOR_INVALID_CHAR "invalid character. Each color is composed of \
three numbers separated by spaces."

# define MISSING_COLOR_ID "identifier and color values missing"
# define MISSING_POS_ID "identifier and path missing"
# define INVALID_ID "invalid identifier"

/*PARSING*/
int		parser(int argc, char **argv, t_data *data);

/*PARSING UTILS*/
bool	open_cub_file(int *fd, char *cub);
bool	read_bytes(int fd, char *c);
bool	check_missing_ids(t_data * data);

/*PARSE IDENTIFIERS*/
int	parse_identifiers(t_data *data, int fd);

/*GET TEXTURES*/
void	init_textures(t_texture *t);
bool	get_path(char **path, char c, int fd, char *id);
bool	path_is_valid(char *path, char *id);

/*GET COLORS*/
void	init_colors(t_color *ceiling, t_color *floor);
bool	get_color(t_color *rgb, char c, int fd, char id);

/*FILL ARRAY*/
bool	fill_array(t_data *data, int fd, char *cub, int start);

/*PARSING PLAYER POSITION*/
bool	parse_player_pos(char **map, t_data *data);

/*CHECK ERROR MAP*/
bool	check_map(t_map *m, int x, int y);

/*DISPLAY*/
void	display_array(char **array);
bool	display_map_error(char **map, char *error);
bool	display_err(char *error, char *id);
void	display_string(char *id, char *s);

#endif