/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/15 20:29:57 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

#include "cub3d.h"
#include <stdbool.h>

# define NO_MAP 2
# define MAP_TOO_SMALL 3
# define WALL_ERROR 4
# define MAP_CHAR_ERROR 5

/*PARSING*/
bool	open_cub_file(int *fd, char *cub);

/*FILL ARRAY*/
bool	fill_array(t_data *data, int fd, char *cub);

/*PARSING PLAYER POSITION*/
bool	parse_player_pos(char **map, t_data *data);

/*CHECK ERROR MAP*/
bool	check_map(t_map *m, int x, int y);

/*UTILS*/
bool	display_map_error(char **map, int error);
void	display_string(char *id, char *s);

#endif