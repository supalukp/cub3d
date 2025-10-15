/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/15 20:30:43 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror

bool	open_cub_file(int *fd, char *cub)
{
	*fd = open(cub, O_RDONLY);
	if (*fd == -1)
	{
		perror("Error: .cub file failed to open");
		return (ERROR);
	}
	return (SUCCESS);
}

static bool	parse_map(t_data *data, int fd, char *cub)
{
	if (fill_array(data, fd, cub) == ERROR)
		return (ERROR);
	if (parse_player_pos(data->map.array, data) == ERROR)
		return (ERROR);
	if (check_map(&data->map, data->p.x, data->p.y) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

// static bool	parse_identifiers(t_data *data, int fd)
// {
// 	size_t	i;
// 	ssize_t	bytes;
// 	char	c;
// 	char *buffer;
	
// 	i = 0;
// 	while(true)
// 	{
// 		bytes = read(fd, &c, 1);
// 		if (bytes <= 0)
// 			break ;
// 		if (i > 0)
// 		{}
// 		if (i == 0 && c == '\n')
// 			break ;
// 	}
// 	//parse id
// 	//parse path
// }

int	parser(int argc, char **argv, t_data *data)
{
	int		fd;

	fd = -1;
	if (argc <= 1)
	{
		write(STDERR_FILENO, "Error: missing .cub file\n", 25);
		return (ERROR);
	}
	// if (open_cub_file(&fd, argv[1]) == ERROR)
	// 	return (ERROR);
	// parse_identifiers(data, fd)
	// display_string(data->t->NO);
	// display_string(data->t->SO);
	// display_string(data->t->WE);
	// display_string(data->t->EA);
	// close(fd);
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (ERROR);
	if (parse_map(data, fd, argv[1]) == ERROR)
		return (ERROR);
	ft_printf("player: x: %d, y: %d, dir: %d\n", data->p.x, data->p.y, data->d);
	ft_printf("map: x: %d, y: %d\n", data->map.x, data->map.y);
	display_array(data->map.array);
	return (SUCCESS);
}
