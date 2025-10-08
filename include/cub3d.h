/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 11:49:11 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/07 19:21:06 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include <mlx.h>
#include "../libft/libft.h"

/*PARSING*/
int parser(int argc, char **argv);

/*UTILS*/
void	display_array(char **res);

/*CLEAN*/
void	clean_array(char **res);

#endif
