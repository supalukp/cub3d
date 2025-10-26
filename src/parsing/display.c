/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 18:35:51 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/26 19:27:36 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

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

bool	display_err(char *error, char *id)
{
	ft_printf("Error: ");
	display_string(id, error);
	return (ERROR);
}

bool	display_map_error(char **map, int error)
{
	if (error == NO_MAP)
		ft_printf("Error: map does not exist\n");
	if (error == MAP_TOO_SMALL)
		ft_printf("Error: map is too small\n");
	if (error == WALL_ERROR)
		ft_printf("Error: map must be surrounded by walls\n");
	if (error == MAP_CHAR_ERROR)
		ft_printf("Error: map can contain N, E, S, W, 1, 0, space\n");
	if (!map)
		return (ERROR);
	clean_array(map);
	return (ERROR);
}
