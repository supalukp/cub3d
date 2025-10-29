/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_ids_errors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 13:19:34 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/29 13:54:08 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	check_missing_ids2(t_data *data)
{
	if (!data->t.south && !data->t.east)
		return (display_err(MISSING_POS_ID, "SO and EA"));
	else if (!data->t.south && !data->t.west)
		return (display_err(MISSING_POS_ID, "SO and WE"));
	else if (!data->t.west && !data->t.east)
		return (display_err(MISSING_POS_ID, "WE and EA"));
	else if (!data->t.north)
		return (display_err(MISSING_POS_ID, "NO"));
	else if (!data->t.east)
		return (display_err(MISSING_POS_ID, "EA"));
	else if (!data->t.west)
		return (display_err(MISSING_POS_ID, "WE"));
	else if (!data->t.south)
		return (display_err(MISSING_POS_ID, "SO"));
	else if (data->c.r == -1 && data->c.g == -1 && data->c.b == -1
		&& data->f.r == -1 && data->f.g == -1 && data->f.b == -1)
		return (display_err(MISSING_COLOR_ID, "C and F"));
	else if (data->c.r == -1 && data->c.g == -1 && data->c.b == -1)
		return (display_err(MISSING_COLOR_ID, "C"));
	else if (data->f.r == -1 && data->f.g == -1 && data->f.b == -1)
		return (display_err(MISSING_COLOR_ID, "F"));
	return (SUCCESS);
}

static int	check_missing_ids(t_data *data)
{
	if (!data->t.north && !data->t.south && !data->t.east && !data->t.west)
		return (display_err(MISSING_POS_ID, "NO, SO, EA and WE"));
	else if (!data->t.north && !data->t.east && !data->t.west)
		return (display_err(MISSING_POS_ID, "NO, EA and WE"));
	else if (!data->t.north && !data->t.west && !data->t.south)
		return (display_err(MISSING_POS_ID, "NO, WE and SO"));
	else if (!data->t.north && !data->t.south && !data->t.east)
		return (display_err(MISSING_POS_ID, "NO, SO and EA"));
	else if (!data->t.west && !data->t.south && !data->t.east)
		return (display_err(MISSING_POS_ID, "WE, SO and EA"));
	else if (!data->t.north && !data->t.east)
		return (display_err(MISSING_POS_ID, "NO and EA"));
	else if (!data->t.north && !data->t.west)
		return (display_err(MISSING_POS_ID, "NO and WE"));
	else if (!data->t.north && !data->t.south)
		return (display_err(MISSING_POS_ID, "NO and SO"));
	if (check_missing_ids2(data) == ERROR)
		return (ERROR);
	return (SUCCESS);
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
