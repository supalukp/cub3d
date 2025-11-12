/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_identifiers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:31:12 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/12 20:46:23 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

void	init_colors(t_color *ceiling, t_color *floor)
{
	ceiling->r = ERROR;
	ceiling->g = ERROR;
	ceiling->b = ERROR;
	floor->r = ERROR;
	floor->g = ERROR;
	floor->b = ERROR;
}

void	init_textures(t_texture *t, bool *door)
{
	t->north = NULL;
	t->south = NULL;
	t->east = NULL;
	t->west = NULL;
	t->door = NULL;
	if (door)
		*door = false;
}
