/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_identifiers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:31:12 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/29 20:31:41 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	init_colors(t_color *ceiling, t_color *floor)
{
	ceiling->r = -1;
	ceiling->g = -1;
	ceiling->b = -1;
	floor->r = -1;
	floor->g = -1;
	floor->b = -1;
}

void	init_textures(t_texture *t)
{
	t->north = NULL;
	t->south = NULL;
	t->east = NULL;
	t->west = NULL;
}
