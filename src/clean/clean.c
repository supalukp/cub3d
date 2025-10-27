/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:20:15 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 13:54:30 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdlib.h>

void	clean_array(char **array)
{
	size_t	i;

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
	if (t->NO)
		free(t->NO);
	if (t->SO)
		free(t->SO);
	if (t->EA)
		free(t->EA);
	if (t->WE)
		free(t->WE);
}
