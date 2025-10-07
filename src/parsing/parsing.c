/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/07 19:12:24 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <unistd.h> //write et FILENO
#include <stdbool.h> //boolean
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <stdio.h> //perror
#include <stdlib.h> //free

static bool	open_cub_file(int *fd, char *cub)
{
	*fd = open(cub, O_RDONLY);
	if (*fd == -1)
	{
		perror("Error: .cub file failed to open");
		return (1);
	}
	return (0);
}

static bool	get_nb_lines(int fd, size_t *nb_lines)
{
	char	*line;

	*nb_lines = 0;
	while (true)
	{
		(*nb_lines)++;
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
	}
	return (0);
}

static bool	alloc_array(size_t nb_lines, char ***res)
{
	*res = malloc(sizeof(char *) * nb_lines);
	if (!*res)
	{
		perror("Error: malloc");
		return (1);
	}
	return (0);
}

static void	fill_array(int fd, size_t *nb_lines, char ***res)
{
	size_t	i;

	i = 0;
	while (i < *nb_lines)
	{
		(*res)[i] = get_next_line(fd);
		if (!(*res)[i])
			break ;
		i++;
	}
}

static void	display_array(char **res)
{
	size_t	i;

	i = 0;
	while (res[i])
	{
		ft_printf("%s", res[i]);
		i++;
	}
}

static void	clean_array(char **res)
{
	size_t	i;

	i = 0;
	while (res[i])
	{
		free(res[i]);
		i++;
	}
	free(res);
}

static bool	read_cub_file(int fd, char *cub)
{
	char	**res;
	size_t	nb_lines;

	if (open_cub_file(&fd, cub) == 1)
		return (1);
	if (get_nb_lines(fd, &nb_lines) == 1)
		return (1);
	close(fd);
	if (open_cub_file(&fd, cub) == 1)
		return (1);
	if (alloc_array(nb_lines, &res) == 1)
	{
		close(fd);
		return (1);
	}
	fill_array(fd, &nb_lines, &res);
	close(fd);
	display_array(res);
	clean_array(res);
	return (0);
}

int	parser(int argc, char **argv)
{
	int	fd;

	fd = -1;
	if (argc <= 1)
	{
		write(STDERR_FILENO, "Error: missing .cub file\n", 25);
		return (1);
	}
	if (read_cub_file(fd, argv[1]) == 1)
		return (1);
	return (0);
}
