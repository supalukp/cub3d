/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/30 17:08:04 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	parse_map(t_data *data, int fd, char *cub, int start)
{
	if (fill_array(data, fd, cub, start) == ERROR)
		return (ERROR);
	if (parse_player_pos(data->map.array, data) == ERROR)
		return (ERROR);
	if (check_map(&data->map, data->p.x, data->p.y) == ERROR)
		return (ERROR);
	return (SUCCESS);
}

int	parser(int argc, char **argv, t_data *data)
{
	int	fd;
	int	ret;

	fd = -1;
	if (argc <= 1)
		return (display_err(MISSING_FILE, NULL));
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (ERROR);
	ret = parse_identifiers(data, fd);
	close(fd);
	if (ret == -1)
		return (clean_and_return(NULL, &data->t, ERROR));
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (clean_and_return(NULL, &data->t, ERROR));
	if (parse_map(data, fd, argv[1], ret) == ERROR)
		return (clean_and_return(NULL, &data->t, ERROR));
	return (SUCCESS);
}
