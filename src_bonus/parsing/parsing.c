/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/13 18:01:26 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

static int	check_cub_extension(char *cub)
{
	char	*tmp;

	tmp = ft_strrchr(cub, '.');
	if (!tmp || ft_strncmp(tmp, ".cub", 4) != SUCCESS)
		return (display_err(WRONG_EXTENSION, cub));
	return (SUCCESS);
}

static int	parse_map(t_data *data, int fd, char *cub, int start)
{
	if (fill_array(data, fd, cub, start) == ERROR)
		return (ERROR);
	if (parse_player_pos(data->map.array, data) == ERROR)
		return (ERROR);
	if (check_map(&data->map, data->p.x, data->p.y, &data->door) == ERROR)
		return (ERROR);
	if (data->door == true && (!data->t.door_closed))
	{
		clean_array(data->map.array);
		return (display_err(MISSING_POS_ID, "D"));
	}
	if (data->door == true && (!data->t.door_opened))
	{
		clean_array(data->map.array);
		return (display_err(MISSING_POS_ID, "d"));
	}
	return (SUCCESS);
}

int	parser(int argc, char **argv, t_data *data)
{
	int	fd;
	int	ret;

	if (argc <= 1)
		return (display_err(MISSING_FILE, NULL));
	if (check_cub_extension(argv[1]) == ERROR)
		return (ERROR);
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (ERROR);
	ret = parse_identifiers(data, fd);
	close(fd);
	if (ret == ERROR)
		return (clean_and_return(NULL, &data->t, ERROR));
	if (open_cub_file(&fd, argv[1]) == ERROR)
		return (clean_and_return(NULL, &data->t, ERROR));
	if (parse_map(data, fd, argv[1], ret) == ERROR)
		return (clean_and_return(NULL, &data->t, ERROR));
	return (SUCCESS);
}
