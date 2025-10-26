/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:54:30 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/26 21:49:03 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror
#include <stdlib.h> //malloc, realloc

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


static bool read_bytes(int fd, char *c)
{
	ssize_t	bytes;
	
	bytes = read(fd, c, 1);
	if (bytes <= 0)
	{
		printf("ERROR READ\n");
		return (ERROR);
	}
	return (SUCCESS);
}

static bool	get_path(t_data *data, char c, int fd, char *id)
{
	char	*path;
	int		size;
	int		i;
	
	(void) data;
	size = 5;
	path = malloc(sizeof(char) * (size + 1));
	if (!path)
		return (ERROR);
	ft_memset(path, '\0', size + 1);
	printf("GETTING PATH for %s\n", id);
	if (c == '\n' || c == '\0')
		return (SUCCESS);
	i = 0;
	if (c != ' ')
	{
		path[0] = c;
		i++;
	}
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			break ;
		if (c == '\n' || c == '\0')
			break ;
		if (c == ' ')
			continue ;
		if (i >= size - 1)
		{
			int new_size = size * 2;
			char *tmp_path = realloc(path, sizeof(char) * (new_size + 1));
			if (!tmp_path)
			{
				printf("ERROR REALLOC\n");
				free(path);
				return (ERROR);
			}
			ft_memset(tmp_path + size, '\0', new_size - size + 1);
			path = tmp_path;
			size = new_size;
		}
		path[i] = c;
		i++;
	}
	printf("%s\n", path);
	free(path);
	//comment utiliser le contenu de char *id pour remplir le bon path dans data->t->NO/WE/SO/EA
	return (SUCCESS);
}

static bool	parse_id(t_data *data, char c, int fd, char *id)
{
	if (c == id[0])
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR) ; //to break
		if (c == id[1])
		{
			if (read_bytes(fd, &c) == ERROR)
				return (ERROR) ; //to break
			if (c == ' ')
			{
				if (get_path(data, c, fd, id) == ERROR)
					return (display_err(PATH_ERROR, id));
			}
			else
				display_err(SPACE_ERROR, id);
		}
		else
			display_err(ID_ERROR, id);
	}
	return (SUCCESS);
}

static int	parse_identifiers(t_data *data, int fd)
{
	ssize_t	i;
	char c;

	i = 0;
	while(true)
	{
		if (read_bytes(fd, &c) == ERROR)
			break ;
		
		if (parse_id(data, c, fd, "NO") == ERROR || parse_id(data, c, fd, "SO") == ERROR
		|| parse_id(data, c, fd, "EA") == ERROR || parse_id(data, c, fd, "WE") == ERROR)
			break;
		// printf("%c", c);
		if (c == '1' || c == '0')
			break ;
	}
	printf("FOUND START MAP\n");
	return (SUCCESS);
}

static void	init_textures(t_texture *t)
{
	t->NO = NULL;
	t->SO = NULL; 
	t->EA = NULL;
	t->WE = NULL;
}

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
	if (ret == -1)
		return (ERROR);
	// display_string(data->t.NO);
	// display_string(data->t.SO);
	// display_string(data->t.WE);
	// display_string(data->t.EA);
	// free(data->t.NO);
	// free(data->t.SO);
	// free(data->t.EA);
	// free(data->t.WE);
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
