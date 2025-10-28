/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:40:03 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/28 16:55:06 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static bool	parse_texture(char **path, char c, int fd, char *id)
{
	if (read_bytes(fd, &c) == ERROR)
		return (ERROR);
	if (c == id[1])
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR);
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

static bool	parse_color(t_color *rgb, char c, int fd, char id)
{

	if (read_bytes(fd, &c) == ERROR)
		return (ERROR);
	if (c == ' ')
	{
		if (get_color(rgb, c, fd, id) == ERROR)
			return (ERROR);
		if (rgb->r == -1 || rgb->g == -1 || rgb->b == -1)
			return (display_err(COLOR_MISSING, &id));
	}
	else
		return (display_err(COLOR_SPACE_ERROR, &id));
	return (SUCCESS);
}

int parse_id(t_data *data, int fd, char c)
{
	if (c == 'N')
		return (parse_texture(&data->t.north, c, fd, "NO"));
	else if (c == 'S')
		return (parse_texture(&data->t.south, c, fd, "SO"));
	else if (c == 'E')
		return (parse_texture(&data->t.east, c, fd, "EA"));
	else if (c == 'W')
		return (parse_texture(&data->t.west, c, fd, "WE"));
	else if (c == 'F')
		return (parse_color(&data->f, c, fd, 'F'));
	else
		return (parse_color(&data->c, c, fd, 'C'));
}

int	parse_identifiers(t_data *data, int fd)
{
	ssize_t	i;
	char	c;
	int count;
	
	i = 0;
	count = 0;
	init_textures(&data->t);
	init_colors(&data->c, &data->f);
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			break ;
		if (c == '\n')
			count++;
		if (c == ' ' || c == '\n')
			continue ;
		if (c == '1' || c == '0')
			break ;
		if (c == 'N' || c == 'S' || c == 'W' || c == 'E' || c == 'F' || c == 'C')
		{
			if(parse_id(data, fd, c) == ERROR)
				return (-1);
			count++;
		}
		else
		{
			ft_printf("c: -%c-\n", c);
			display_err(INVALID_ID, NULL);
			return (-1);
		}
	}
	ft_printf("C: RED: %d GREEN: %d BLUE: %d\n", data->c.r, data->c.g, data->c.b);
	ft_printf("F: RED: %d GREEN: %d BLUE: %d\n", data->f.r, data->f.g, data->f.b);
	if (check_missing_ids(data) == ERROR)
		return (-1);
	return (count);
}
