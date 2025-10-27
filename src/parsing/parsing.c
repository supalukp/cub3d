/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 16:24:24 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

// static bool	parse_map(t_data *data, int fd, char *cub)
// {
// 	if (fill_array(data, fd, cub) == ERROR)
// 		return (ERROR);
// 	if (parse_player_pos(data->map.array, data) == ERROR)
// 		return (ERROR);
// 	if (check_map(&data->map, data->p.x, data->p.y) == ERROR)
// 		return (ERROR);
// 	return (SUCCESS);
// }

int	parser(int argc, char **argv, t_data *data)
{
	int	fd;
	int	ret;

	fd = -1;
	if (argc <= 1)
	{
		write(STDERR_FILENO, "Error: missing .cub file\n", 25);
		return (ERROR);
	}
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (ERROR);
	init_textures(&data->t);
	ret = parse_identifiers(data, fd);
	if (ret != 0)
	{
		close(fd);
		clean_textures(&data->t);
		return (ERROR);
	}
	display_string("NO", data->t.north);
	display_string("SO", data->t.south);
	display_string("WE", data->t.west);
	display_string("EA", data->t.east);
	clean_textures(&data->t);
	close(fd);
	// if (open_cub_file(&fd, argv[1]) == ERROR)
	// 	return (ERROR);
	// if (parse_map(data, fd, argv[1]) == ERROR)
	// 	return (ERROR);
	// ft_printf("player: x: %d, y: %d, dir: %d\n", data->p.x, data->p.y, data->d);
	// ft_printf("map: x: %d, y: %d\n", data->map.x, data->map.y);
	// display_array(data->map.array);
	return (SUCCESS);
}
