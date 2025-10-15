/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:18:37 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/15 20:06:41 by eelissal         ###   ########lyon.fr   */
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

int	ft_strcmp(const char *s1, const char *s2)
{
	unsigned char	*c1;
	unsigned char	*c2;
	size_t			i;

	c1 = (unsigned char *)s1;
	c2 = (unsigned char *)s2;
	i = 0;
	while ((c1[i] != '\0' || c2[i] != '\0'))
	{
		if (c1[i] > c2[i])
			return (1);
		if (c1[i] < c2[i])
			return (-1);
		i++;
	}
	if (c1[i] > c2[i])
		return (1);
	if (c1[i] < c2[i])
		return (-1);
	return (0);
}
