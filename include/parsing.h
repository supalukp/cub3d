/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:17:13 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/08 17:48:41 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

#include "cub3d.h"
#include <stdbool.h>

/*PARSING*/
bool	open_cub_file(int *fd, char *cub);

/*GET_MAP*/
bool	get_map(t_data *data, int fd, char *cub);

#endif