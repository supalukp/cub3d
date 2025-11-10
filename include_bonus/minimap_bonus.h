/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:30:27 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/10 16:39:17 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIMAP_BONUS_H
# define MINIMAP_BONUS_H

# define MINI_WIDTH 320
# define MINI_HEIGHT 240
# define MINI_TILE 20
# define WALL_COLOR 0
# define SPACE_COLOR 0xFFFFFF
# define BG_COLOR 0xFF0000

typedef struct s_game	t_game;

struct s_minimap_bonus
{
	int		width;
	int		height;
	int		tile_size;
	int		color_wall;
	int		color_door_closed;
	int		color_door_open;
	int		color_space;
	int		color_bg;
	double	player_map_x;
	double	player_map_y;
	double	center_x;
	double	center_y;
	double	blocks;
	double	scale_x;
	double	scale_y;
};

void	minimap_init(t_game *game);
void	draw_square_from_center(int x, int y, int size, t_game *game);
void	draw_line(t_game *game, int line_len, int color);
void	minimap(t_game *game);

#endif
