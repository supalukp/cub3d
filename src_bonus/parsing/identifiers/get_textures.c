/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_textures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:35:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/24 11:09:20 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror
#include <stdlib.h> //malloc, realloc

int	path_is_valid(char *path, char *id)
{
	int	fd;

	if (path[0] == '\0')
		return (display_err(NO_PATH, id));
	fd = open(path, O_RDONLY);
	if (fd == ERROR)
	{
		if (!path)
			ft_printf("Error\n%s: path: ", id);
		else
			ft_printf("Error\n%s: %s: ", id, path);
		perror("");
		return (ERROR);
	}
	close(fd);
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
			return (ERROR);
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
		if (read_bytes(fd, &c) == ERROR)
			return (display_err(READ_ERROR, id));
		if (c == '\n' || c == '\0')
			break ;
		if (c == ' ' && i == 0)
			continue ;
		if (realloc_path(&path, &size, i) == ERROR)
			return (display_err(PATH_REALLOC_ERROR, id));
		(*path)[i] = c;
		i++;
	}
	return (SUCCESS);
}
