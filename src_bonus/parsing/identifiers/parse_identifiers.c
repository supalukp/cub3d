/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:40:03 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/24 11:21:46 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

static int	parse_texture(char **path, char c, int fd, char *id)
{
	if ((c != 'D' && c != 'd' && read_bytes(fd, &c) == ERROR) || c == '\0')
		return (display_err(INVALID_ID, id));
	if (((c == 'D' || c == 'd') && c == id[0]) || c == id[1])
	{
		if (read_bytes(fd, &c) == ERROR || c == '\0')
			return (display_err(NO_PATH, id));
		if (c == ' ')
		{
			if (get_path(path, c, fd, id) == ERROR)
				return (ERROR);
			if (path_is_valid(*path, id) == ERROR)
				return (ERROR);
		}
		else
			return (display_err(PATH_SPACE_ERROR, id));
	}
	else
		return (display_err(INVALID_ID, id));
	return (SUCCESS);
}

static int	parse_color(t_color *rgb, char c, int fd, char *id)
{
	if (read_bytes(fd, &c) == ERROR || c == '\0')
		return (display_err(COLOR_MISSING, id));
	if (c == ' ')
	{
		if (get_color(rgb, c, fd, id) == ERROR)
			return (ERROR);
		if (rgb->r == ERROR || rgb->g == ERROR || rgb->b == ERROR)
			return (display_err(COLOR_MISSING, id));
	}
	else
		return (display_err(COLOR_SPACE_ERROR, id));
	return (SUCCESS);
}

static int	parse_id(t_data *data, int fd, char c)
{
	if (c == 'N')
		return (parse_texture(&data->t.north, c, fd, "NO"));
	else if (c == 'S')
		return (parse_texture(&data->t.south, c, fd, "SO"));
	else if (c == 'E')
		return (parse_texture(&data->t.east, c, fd, "EA"));
	else if (c == 'W')
		return (parse_texture(&data->t.west, c, fd, "WE"));
	else if (c == 'D')
		return (parse_texture(&data->t.door_closed, c, fd, "D"));
	else if (c == 'd')
		return (parse_texture(&data->t.door_opened, c, fd, "d"));
	else if (c == 'F')
		return (parse_color(&data->f, c, fd, "F"));
	else
		return (parse_color(&data->c, c, fd, "C"));
}

static int	read_ids(t_data *data, int fd)
{
	int		count;
	char	c;

	count = 0;
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (display_err(READ_ERROR, NULL));
		if (c == '\n')
			count++;
		if (c == ' ' || c == '\n')
			continue ;
		if (c == '1' || c == '0' || c == '\0')
			break ;
		if (c == 'N' || c == 'S' || c == 'W' || c == 'E'
			|| c == 'D' || c == 'd' || c == 'F' || c == 'C')
		{
			if (parse_id(data, fd, c) == ERROR)
				return (ERROR);
			count++;
		}
		else
			return (display_err(INVALID_ID, NULL));
	}
	return (count);
}

int	parse_identifiers(t_data *data, int fd)
{
	int	count;

	count = 0;
	init_textures(&data->t, &data->door);
	init_colors(&data->c, &data->f);
	count = read_ids(data, fd);
	if (count == ERROR)
		return (ERROR);
	if (check_error_ids(data) == ERROR)
		return (ERROR);
	return (count);
}
