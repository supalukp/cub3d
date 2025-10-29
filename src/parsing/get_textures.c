/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_textures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:35:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/29 14:25:33 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror
#include <stdlib.h> //malloc, realloc

void	init_textures(t_texture *t)
{
	t->north = NULL;
	t->south = NULL;
	t->east = NULL;
	t->west = NULL;
}

int	path_is_valid(char *path, char *id)
{
	// int	fd;
	//
	if (path[0] == '\0')
		return (display_err(NO_PATH, id));
	// fd = open(path, O_RDONLY); //TODO to put back when texture path exists
	// if (fd == -1)
	// {
	// 	ft_printf("Error: %s: ", id);
	// 	perror("");
	// 	return (ERROR);
	// }
	// close(fd);
	return (SUCCESS);
}

static int	alloc_path(char ***path, size_t *size)
{
	*size = 5;
	**path = malloc(sizeof(char) * ((*size) + 1));
	if (!(**path))
		return (ERROR);
	ft_memset(**path, '\0', *size + 1);
	return (SUCCESS);
}

static int	realloc_path(char ***path, size_t *size, size_t i)
{
	size_t	new_size;
	char	*tmp_path;

	if (i >= (*size) - 1)
	{
		new_size = (*size) * 2;
		tmp_path = ft_realloc_char(**path, *size, new_size);
		if (!tmp_path)
		{
			free(**path);
			return (ERROR);
		}
		ft_memset(tmp_path + (*size), '\0', new_size - (*size) + 1);
		**path = tmp_path;
		*size = new_size;
	}
	return (SUCCESS);
}

int	get_path(char **path, char c, int fd, char *id)
{
	size_t	size;
	size_t	i;

	if (*path)
		return (display_err(DOUBLE_PATH_ERROR, id));
	if (alloc_path(&path, &size) == ERROR)
		return (display_err(PATH_ALLOC_ERROR, id));
	i = 0;
	while (true)
	{
		if (read_bytes(fd, &(c)) == ERROR)
			break ;
		if (c == '\n')
			break ;
		if (c == ' ')
			continue ;
		if (realloc_path(&path, &size, i) == ERROR)
			return (display_err(PATH_REALLOC_ERROR, id));
		(*path)[i] = c;
		i++;
	}
	return (SUCCESS);
}
