/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:41:55 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/04 14:43:17 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"
#include <sys/stat.h> //open
#include <fcntl.h> //open
#include <unistd.h> //write, read, FILENO
#include <stdio.h> //perror

int	open_cub_file(int *fd, char *cub)
{
	*fd = open(cub, O_RDONLY);
	if (*fd == ERROR)
	{
		if (cub)
			ft_printf("%s: ", cub);
		perror("");
		return (ERROR);
	}
	return (SUCCESS);
}

int	read_bytes(int fd, char *c)
{
	ssize_t	bytes;

	bytes = read(fd, c, 1);
	if (bytes <= 0)
		return (ERROR);
	return (SUCCESS);
}
