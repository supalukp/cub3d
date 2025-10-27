/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:40:03 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 17:11:08 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror

void	init_textures(t_texture *t)
{
	t->north = NULL;
	t->south = NULL;
	t->east = NULL;
	t->west = NULL;
}

// static bool	path_is_valid(char *path, char *id)
// {
// 	int	fd;
	
// 	fd = open(path, O_RDONLY);
// 	if (fd == -1)
// 	{
// 		ft_printf("Error: %s: ", id);
// 		perror("");
// 		return (ERROR);
// 	}
// 	close(fd);
// 	return (SUCCESS);
// }

static bool	parse_texture(char **path, char c, int fd, char *id)
{
	if (c == id[0])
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
				// if (path_is_valid(*path, id) == ERROR)
				// 	return (ERROR);
			}
			else
				return (display_err(PATH_SPACE_ERROR, id));
		}
		else
			return (display_err(ID_ERROR, id));
	}
	return (SUCCESS);
}

static bool	parse_color(t_color *rgb, char c, int fd, char id)
{
	(void) rgb;
	if (c == id)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR);
		if (c == ' ')
		{
			ft_printf("GET COLORS\n");
			if (read_bytes(fd, &c) == ERROR)
				return (ERROR);
			if (c == '\n' || c == '\0')
				return (SUCCESS) ;
			// if (get_colors(rgb, c, fd, id) == ERROR)
			// 	return (ERROR);
			//check if colors are valid (between 0 and 255)
		}
		else
			return (display_err(COLOR_SPACE_ERROR, &id));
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
		if (parse_texture(&data->t.north, c, fd, "NO") == ERROR
			|| parse_texture(&data->t.south, c, fd, "SO") == ERROR
			|| parse_texture(&data->t.east, c, fd, "EA") == ERROR
			|| parse_texture(&data->t.west, c, fd, "WE") == ERROR
			|| parse_color(&data->f, c, fd, 'F') == ERROR
			|| parse_color(&data->c, c, fd, 'C') == ERROR)
			return (ERROR);
		if (c == '1' || c == '0')
			break ;
	}
	//check if all identifiers exists, if not, return error for each one missing
	//return int of the end of the identifiers/beginning of the map
	return (SUCCESS);
}
