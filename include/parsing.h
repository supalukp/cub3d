/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/24 10:48:42 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "cub3d.h"
# include <stdbool.h>

/*ERRORS*/
# define MISSING_FILE "Missing .cub file"
# define WRONG_EXTENSION "file extension must be .cub"
# define READ_ERROR "Read failed"

# define MAP_ALLOC "map allocation failed"
# define NO_MAP "Map does not exist"
# define MAP_TOO_SMALL "Map is too small"
# define WALL_ERROR "Map must be surrounded by walls"
# define NEWLINES_IN_MAP "Newlines inside the map"
# define MAP_CHAR_ERROR "Map can contain N, E, S, W, 1, 0, space"
# define NO_PLAYER_POS "Player position not found. Use N, E, S or W."
# define MULTIPLE_PLAYER "Multiple player position given"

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
three numbers separated by commas."
# define SPACE_IN_NB "space inside a color value"
# define COMMA_MISPLACED "a comma is misplaced"
# define COMMA_END_ERROR "comma is unused at the end"
# define SAME_COLOR "same color for both floor and ceiling is invalid."

# define MISSING_COLOR_ID "identifier and color values missing at the \
beginning of the file"
# define MISSING_POS_ID "identifier and path missing at the beginning of\
 the file"
# define INVALID_ID "Invalid identifier"

/*PARSING*/
int		parser(int argc, char **argv, t_data *data);

/*PARSE IDENTIFIERS*/
int		parse_identifiers(t_data *data, int fd);

/*INIT IDENTIFIERS*/
void	init_colors(t_color *ceiling, t_color *floor);
void	init_textures(t_texture *t);

/*CHECK ERROR IDENTIFIERS*/
int		check_error_ids(t_data *data);

/*PARSING UTILS*/
int		open_cub_file(int *fd, char *cub);
int		read_bytes(int fd, char *c);

/*GET TEXTURES*/
int		get_path(char **path, char c, int fd, char *id);
int		path_is_valid(char *path, char *id);

/*GET COLORS*/
int		get_color(t_color *rgb, char c, int fd, char *id);

/*FILL ARRAY*/
int		fill_array(t_data *data, int fd, char *cub, int start);

/*PARSING PLAYER POSITION*/
int		parse_player_pos(char **map, t_data *data);

/*CHECK ERROR MAP*/
int		check_error_map_size(int fd, int height, int width);
int		check_map(t_map *m, int x, int y);

#endif