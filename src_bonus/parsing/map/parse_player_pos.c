/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_player_pos.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 15:30:19 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/10 15:04:13 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

static int	get_position(int x, int y, t_side cd, t_data *data)
{
	data->p.x = x;
	data->p.y = y;
	data->d = cd;
	return (SUCCESS);
}

int	parse_player_pos(char **map, t_data *data)
{
	int	y;
	int	x;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'N')
				return (get_position(x, y, N, data));
			else if (map[y][x] == 'E')
				return (get_position(x, y, E, data));
			else if (map[y][x] == 'S')
				return (get_position(x, y, S, data));
			else if (map[y][x] == 'W')
				return (get_position(x, y, W, data));
			x++;
		}
		y++;
	}
	display_map_error(map, NO_PLAYER_POS);
	return (ERROR);
}
