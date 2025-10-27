/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 17:50:12 by eelissal         ###   ########lyon.fr   */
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
# define MAP_CHAR_ERROR "map can contain N, E, S, W, 1, 0, space" //D for bonuses

# define NO_PATH_ERROR "no path found"
# define PATH_ALLOC_ERROR "path allocation failed"
# define PATH_REALLOC_ERROR "path reallocation failed"
# define PATH_DOUBLE_ERROR "multiple paths given for the same identifier"
# define PATH_ERROR "invalid path"
# define PATH_SPACE_ERROR "missing space between identifier and path"

# define COLOR_SPACE_ERROR "missing space between identifier and values"
# define NO_COLOR_ERROR "no color found"

# define ID_ERROR "invalid identifier"

/*PARSING*/
int		parser(int argc, char **argv, t_data *data);

/*PARSING UTILS*/
bool	open_cub_file(int *fd, char *cub);
bool	read_bytes(int fd, char *c);

/*PARSE IDENTIFIERS*/
bool	parse_identifiers(t_data *data, int fd);

/*GET TEXTURES*/
void	init_textures(t_texture *t);
bool	get_path(char **path, char c, int fd, char *id);
bool	path_is_valid(char *path, char *id);

/*GET COLORS*/
// static bool	get_color(char *rgb, char c, int fd, char id);

/*FILL ARRAY*/
bool	fill_array(t_data *data, int fd, char *cub);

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