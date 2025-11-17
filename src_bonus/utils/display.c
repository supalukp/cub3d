/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 18:35:51 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 17:51:05 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	display_array(char **array)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (array[i])
	{
		j = 0;
		while (array[i][j])
		{
			ft_printf("-%c", array[i][j]);
			j++;
		}
		ft_printf("- \n");
		i++;
	}
}

void	display_string(char *id, char *s)
{
	if (!id)
		ft_printf("%s\n", s);
	else
		ft_printf("%s: %s\n", id, s);
}

int	display_err(char *error, char *id)
{
	ft_printf("Error\n");
	display_string(id, error);
	return (ERROR);
}

int	display_map_error(char **map, char *error)
{
	ft_printf("Error\n");
	display_string(NULL, error);
	if (!map)
		return (ERROR);
	clean_array(map);
	return (ERROR);
}

void	display_data(t_data *data)
{
	display_string("NO", data->t.north);
	display_string("SO", data->t.south);
	display_string("WE", data->t.west);
	display_string("EA", data->t.east);
	if (data->door == true)
	{
		display_string("D", data->t.door_closed);
		display_string("d", data->t.door_opened);
		ft_printf("door bool is true\n");
	}
	else
		ft_printf("door bool is false\n");
	ft_printf("C: R: %d G: %d B: %d\n", data->c.r, data->c.g, data->c.b);
	ft_printf("F: R: %d G: %d B: %d\n", data->f.r, data->f.g, data->f.b);
	ft_printf("player: x: %d, y: %d, dir: %d\n", data->p.x, data->p.y, data->d);
	ft_printf("map: width: %d, height: %d\n",
		data->map.width, data->map.height);
	display_array(data->map.array);
}
