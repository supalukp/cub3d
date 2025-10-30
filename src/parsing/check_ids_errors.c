/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_ids_errors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 13:19:34 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/30 16:33:14 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	check_missing_ids(t_data *data)
{
	if (data->t.north && data->t.south && data->t.east && data->t.west
		&& data->c.r != -1 && data->c.g != -1 && data->c.b != -1
		&& data->f.r != -1 && data->f.g != -1 && data->f.b != -1)
		return (SUCCESS);
	ft_printf("Error\nMissing ids:\n");
	if (!data->t.north)
		display_string("NO", MISSING_POS_ID);
	if (!data->t.east)
		display_string("EA", MISSING_POS_ID);
	if (!data->t.west)
		display_string("WE", MISSING_POS_ID);
	if (!data->t.south)
		display_string("SO", MISSING_POS_ID);
	if (data->c.r == -1 && data->c.g == -1 && data->c.b == -1)
		display_string("C", MISSING_COLOR_ID);
	if (data->f.r == -1 && data->f.g == -1 && data->f.b == -1)
		display_string("F", MISSING_COLOR_ID);
	return (ERROR);
}

static int	check_error_colors(t_data *data)
{
	if (data->c.r == data->f.r && data->c.g == data->f.g
		&& data->c.b == data->f.b)
		return (display_err(SAME_COLOR, "C and F"));
	return (SUCCESS);
}

int	check_error_ids(t_data *data)
{
	if (check_missing_ids(data) == ERROR)
		return (ERROR);
	if (check_error_colors(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
}
