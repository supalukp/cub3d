/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:40:03 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 15:32:01 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	init_textures(t_texture *t)
{
	t->north = NULL;
	t->south = NULL;
	t->east = NULL;
	t->west = NULL;
}

static bool	parse_texture(t_data *data, char c, int fd, char *id)
{
	if (c == id[0])
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR); //to break
		if (c == id[1])
		{
			if (read_bytes(fd, &c) == ERROR)
				return (ERROR); //to break
			if (c == ' ')
			{
				if (get_path(data, c, fd, id) == ERROR)
					return (ERROR);
				//check if path is valid
			}
			else
				return (display_err(SPACE_ERROR, id));
		}
		else
			return (display_err(ID_ERROR, id));
	}
	return (SUCCESS);
}

static bool	parse_color(t_data *data, char c, int fd, char id)
{
	(void) data;
	if (c == id)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR); //to break
		if (c == ' ')
		{
			ft_printf("GET COLORS\n");
			if (read_bytes(fd, &c) == ERROR)
				return (ERROR);
			if (c == '\n' || c == '\0')
				return (SUCCESS) ;
			// if (get_colors(data, c, fd, id) == ERROR)
			// 	return (ERROR);
			//check if colors are valid (between 0 and 255)
		}
		else
			return (display_err(SPACE_ERROR, &id));
	}
	return (SUCCESS);
}

int	parse_identifiers(t_data *data, int fd)
{
	ssize_t	i;
	char	c;

	i = 0;
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			break ;
		if (parse_texture(data, c, fd, "NO") == ERROR
			|| parse_texture(data, c, fd, "SO") == ERROR
			|| parse_texture(data, c, fd, "EA") == ERROR
			|| parse_texture(data, c, fd, "WE") == ERROR
			|| parse_color(data, c, fd, 'F') == ERROR
			|| parse_color(data, c, fd, 'C') == ERROR)
			return (ERROR);
		if (c == '1' || c == '0')
			break ;
	}
	//check if all identifiers exists, if not, return error for each one missing
	//return int of the end of the identifiers/beginning of the map
	return (SUCCESS);
}
