/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:35:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 15:06:59 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <stdlib.h> //malloc, realloc

static bool	alloc_path(char **path, int *size)
{
	*size = 5;
	*path = malloc(sizeof(char) * ((*size) + 1));
	if (!path)
		return (ERROR);
	ft_memset(*path, '\0', *size + 1);
	return (SUCCESS);
}

static bool	realloc_path(char **path, int *size, int i)
{
	int		new_size;
	char	*tmp_path;

	if (i >= (*size) - 1)
	{
		new_size = (*size) * 2;
		tmp_path = realloc(*path, sizeof(char) * (new_size + 1));
		if (!tmp_path)
		{
			ft_printf("ERROR REALLOC\n");
			free(*path);
			return (ERROR);
		}
		ft_memset(tmp_path + (*size), '\0', new_size - (*size) + 1);
		*path = tmp_path;
		*size = new_size;
	}
	return (SUCCESS);
}

static bool	find_texture_orientation(t_data *data, char *id, char *path)
{
	if (id[0] == 'N' && !data->t.north)
		data->t.north = path;
	else if (id[0] == 'E' && !data->t.east)
		data->t.east = path;
	else if (id[0] == 'S' && !data->t.south)
		data->t.south = path;
	else if (id[0] == 'W' && !data->t.west)
		data->t.west = path;
	else
	{
		free(path);
		return (ERROR);
	}
	return (SUCCESS);
}

static void	copy_read_char(char **path, char c, int *i)
{
	*i = 0;
	if (c != ' ')
	{
		(*path)[0] = c;
		(*i)++;
	}
}

bool	get_path(t_data *data, char c, int fd, char *id)
{
	char	*path;
	int		size;
	int		i;

	if (c == '\n' || c == '\0')
		return (SUCCESS);
	if (alloc_path(&path, &size) == ERROR)
		return (display_err(PATH_ALLOC_ERROR, id));
	// ft_printf("GETTING PATH for %s\n", id);
	copy_read_char(&path, c, &i);
	while (true)
	{
		if (read_bytes(fd, &(c)) == ERROR)
			break ;
		if (c == '\n' || c == '\0')
			break ;
		if (c == ' ')
			continue ;
		if (realloc_path(&path, &size, i) == ERROR)
			return (display_err(PATH_REALLOC_ERROR, id));
		path[i] = c;
		i++;
	}
	if (find_texture_orientation(data, id, path) == ERROR)
		return (display_err(PATH_DOUBLE_ERROR, id));
	// ft_printf("%s\n", path);
	return (SUCCESS);
}
