/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/06 16:53:53 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_BONUS_H
# define PARSING_BONUS_H

# include "cub3d_bonus.h"
# include <stdbool.h>

/*ERRORS*/
# define MISSING_FILE "Missing .cub file"
# define WRONG_EXTENSION "file extension must be .cub"

# define NO_MAP "Map does not exist"
# define MAP_TOO_SMALL "Map is too small"
# define WALL_ERROR "Map must be surrounded by walls"
# define DOOR_EDGE_ERROR "A door cannot lead outside the map"
# define MULTIPLE_DOORS "Multiple doors next to each other is not allowed"
# define DOOR_WALLS_MISSING "A door must be surrounded by walls on each side"
# define BLOCKED_DOOR "A door is blocked by a wall"
# define BAD_POS_DOOR "A door's orientation should follow the same orientation\
 as the wall\nExamples:\n0 1 0      0 0 0\n0 | 0  or  1 _ 1\n0 1 0      0 0 0"
# define NEWLINES_IN_MAP "Newlines inside the map"
# define MAP_CHAR_ERROR "Map can contain:\n - 1 for walls\n - 0 for movable \
space\n - space for padding around the map\n - N, E, S or W for the player \
position\n - _ and | for doors"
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
int		check_map_walls(t_map *m, int x, int y);
int		check_map(t_map *m, int x, int y);

/*CHECK ERROR DOORS*/
int 	check_door_walls(t_map *m, int x, int y);

/*MAP UTILS*/
bool	is_player(char c);
bool	is_map(char c);
bool	is_door(char c);
bool	is_wall(char c);
int		check_above_wall(char c);

#endif