/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:40:03 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 14:57:39 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	init_textures(t_texture *t)
{
	t->NO = NULL;
	t->SO = NULL;
	t->EA = NULL;
	t->WE = NULL;
}

static bool	parse_id(t_data *data, char c, int fd, char *id)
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

int	parse_identifiers(t_data *data, int fd)
{
	ssize_t	i;
	char	c;

	i = 0;
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			break ;
		if (parse_id(data, c, fd, "NO") == ERROR
			|| parse_id(data, c, fd, "SO") == ERROR
			|| parse_id(data, c, fd, "EA") == ERROR
			|| parse_id(data, c, fd, "WE") == ERROR)
			return (ERROR);
		if (c == '1' || c == '0')
			break ;
	}
	//return int of the end of the identifiers/beginning of the map
	return (SUCCESS);
}
