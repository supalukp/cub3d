/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 17:44:11 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 17:46:24 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "raycasting_bonus.h"

bool	is_closed_door(char c)
{
	if (c == 'D')
		return (true);
	return (false);
}

bool	is_opened_door(char c)
{
	if (c == 'd')
		return (true);
	return (false);
}

bool	is_door(char c)
{
	if (is_closed_door(c) || is_opened_door(c))
		return (true);
	return (false);
}
