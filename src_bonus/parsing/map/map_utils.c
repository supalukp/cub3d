/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:17:19 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/06 16:03:38 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

bool	is_player(char c)
{
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		return (true);
	return (false);
}

bool	is_map(char c)
{
	if (c == '0' || c == '1' || c == ' ')
		return (true);
	return (false);
}

bool	is_door(char c)
{
	if (c == '_' || c == '|')
		return (true);
	return (false);
}

bool	is_wall(char c)
{
	if (c == '1')
		return (true);
	return (false);
}

int	check_above_wall(char c)
{
	if (c == ' ')
		return (ERROR);
	return (SUCCESS);
}
