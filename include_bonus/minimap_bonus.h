/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:30:27 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/05 16:03:21 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIMAP_BONUS_H
# define MINIMAP_BONUS_H

#include "raycasting_bonus.h"

#define MINIMAP_P_W 320
#define MINIMAP_P_H 240
#define MINIMAP_W 16
#define MINIMAP_H 12
#define MINI_TILE_SIZE 20

void	draw_minimap_window(t_game *game);
void	draw_mini_wall(t_game *game);
#endif
