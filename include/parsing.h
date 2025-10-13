/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/13 15:50:39 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

#include "cub3d.h"
#include <stdbool.h>

/*PARSING*/
bool	open_cub_file(int *fd, char *cub);

/*PARSING MAP*/
bool	parse_map(t_data *data, int fd, char *cub);

/*PARSING PLAYER POSITION*/
bool	parse_player_pos(char **map, t_data *data);

#endif