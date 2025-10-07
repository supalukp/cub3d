/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/07 17:15:11 by eelissal         ###   ########lyon.fr   */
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

static bool	read_cub_file(int fd, char **argv)
{
	char *line;
	char **res;
	size_t nb_lines;

	if (open_cub_file(&fd, argv[1]) == 1)
		return (1);
	nb_lines = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
		nb_lines++;
	}
	close(fd);
	if (open_cub_file(&fd, argv[1]) == 1)
		return (1);
	res = malloc(sizeof(char *) * nb_lines);
	if (!res)
	{
		perror("Error: malloc");
		return (1);
	}
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		ft_printf("%s", line);
		free(line);
		// if (ft_isspace(c) == true)
		// 	continue ;
		// if ()
/*si c'est NO > sauvegarder l'adresse si elle est correcte (gnl)
si c'est SO > sauvegarder l'adresse si elle est correcte (gnl)
si c'est WE > sauvegarder l'adresse si elle est correcte (gnl)
si c'est EA > sauvegarder l'adresse si elle est correcte (gnl)
si c'est un F > sauvegarder les 3 valeurs si elles sont correctes
si c'est un C > sauvegarder les 3 valeurs si elles sont correctes
si c'est un 1, commencer à parser la map*/
	}
	close(fd);
	// size_t i = 0;
	// while(i < nb_lines)
	// {
	// 	free(res[i]);
	// 	i++;
	// }
	free(res);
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
	if (read_cub_file(fd, argv) == 1)
		return (1);
	return (0);
}
