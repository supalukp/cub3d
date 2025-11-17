/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:20:15 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 17:48:06 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include <stdlib.h>

void	clean_array(char **array)
{
	size_t	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	clean_textures(t_texture *t)
{
	if (t->north)
		free(t->north);
	if (t->south)
		free(t->south);
	if (t->east)
		free(t->east);
	if (t->west)
		free(t->west);
	if (t->door_closed)
		free(t->door_closed);
	if (t->door_opened)
		free(t->door_opened);
}

int	clean_and_return(char **array, t_texture *t, int ret)
{
	if (array)
		clean_array(array);
	if (t)
		clean_textures(t);
	return (ret);
}
