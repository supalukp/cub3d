/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 14:41:55 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/27 14:58:05 by eelissal         ###   ########lyon.fr   */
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

bool	read_bytes(int fd, char *c)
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
