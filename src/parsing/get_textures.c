/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_textures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:35:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 17:54:40 by eelissal         ###   ########lyon.fr   */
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

bool	path_is_valid(char *path, char *id)
{
	// int	fd;
	
	if (path[0] == '\0')
		return (display_err(NO_PATH_ERROR, id));
	// fd = open(path, O_RDONLY); //TODO to put back once we have working textures
	// if (fd == -1)
	// {
	// 	ft_printf("Error: %s: ", id);
	// 	perror("");
	// 	return (ERROR);
	// }
	// close(fd);
	return (SUCCESS);
}

static bool	alloc_path(char ***path, int *size)
{
	*size = 5;
	**path = malloc(sizeof(char) * ((*size) + 1));
	if (!(**path))
		return (ERROR);
	ft_memset(**path, '\0', *size + 1);
	return (SUCCESS);
}

static bool	realloc_path(char ***path, int *size, int i)
{
	int		new_size;
	char	*tmp_path;

	if (i >= (*size) - 1)
	{
		new_size = (*size) * 2;
		tmp_path = realloc(**path, sizeof(char) * (new_size + 1)); //TODO change to only authorised functions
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

bool	get_path(char **path, char c, int fd, char *id)
{
	int		size;
	int		i;

	if (*path)
		return (display_err(PATH_DOUBLE_ERROR, id));
	if (alloc_path(&path, &size) == ERROR)
		return (display_err(PATH_ALLOC_ERROR, id));
	// ft_printf("GETTING PATH for %s\n", id);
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
	// ft_printf("%s\n", *path);
	return (SUCCESS);
}
