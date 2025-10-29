/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_player_pos.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 15:30:19 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/29 13:55:23 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	get_position(int x, int y, t_cd cd, t_data *data)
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
	clean_array(map);
	ft_printf("Error: player position not found. Use N, E, S or W.\n");
	return (ERROR);
}
