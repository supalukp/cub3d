/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 15:01:01 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "cub3d.h"
# include <stdbool.h>

# define NO_MAP 2
# define MAP_TOO_SMALL 3
# define WALL_ERROR 4
# define MAP_CHAR_ERROR 5

# define PATH_ALLOC_ERROR "path allocation failed"
# define PATH_REALLOC_ERROR "path reallocation failed"
# define PATH_DOUBLE_ERROR "multiple paths given for the same identifier"
# define PATH_ERROR "invalid path"
# define SPACE_ERROR "missing space between identifier and path"
# define ID_ERROR "invalid identifier"

/*PARSING*/
int		parser(int argc, char **argv, t_data *data);

/*PARSING UTILS*/
bool	open_cub_file(int *fd, char *cub);
bool	read_bytes(int fd, char *c);

/*PARSE IDENTIFIERS*/
void	init_textures(t_texture *t);
int		parse_identifiers(t_data *data, int fd);

/*GET PATH*/
bool	get_path(t_data *data, char c, int fd, char *id);

/*FILL ARRAY*/
bool	fill_array(t_data *data, int fd, char *cub);

/*PARSING PLAYER POSITION*/
bool	parse_player_pos(char **map, t_data *data);

/*CHECK ERROR MAP*/
bool	check_map(t_map *m, int x, int y);

/*DISPLAY*/
void	display_array(char **array);
bool	display_map_error(char **map, int error);
bool	display_err(char *error, char *id);
void	display_string(char *id, char *s);

#endif