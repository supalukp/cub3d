/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:18:37 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/10 19:21:05 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include <stdlib.h>
#include <string.h>

void	*ft_realloc_char(void *ptr, size_t old_size, size_t new_size)
{
	size_t	copy;
	void	*new_ptr;

	new_size++;
	old_size++;
	if (ptr == NULL)
		return (malloc(sizeof(char) * new_size));
	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}
	new_ptr = malloc(sizeof(char) * new_size);
	if (!new_ptr)
		return (NULL);
	if (old_size > 0)
	{
		if (old_size < new_size)
			copy = old_size;
		else
			copy = new_size;
		ft_memcpy(new_ptr, ptr, copy);
	}
	free(ptr);
	return (new_ptr);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	unsigned char	*c1;
	unsigned char	*c2;
	size_t			i;

	c1 = (unsigned char *)s1;
	c2 = (unsigned char *)s2;
	i = 0;
	while ((c1[i] != '\0' || c2[i] != '\0'))
	{
		if (c1[i] > c2[i])
			return (1);
		if (c1[i] < c2[i])
			return (-1);
		i++;
	}
	if (c1[i] > c2[i])
		return (1);
	if (c1[i] < c2[i])
		return (-1);
	return (0);
}

unsigned int	rgb_to_hex(t_color c)
{
	return (((unsigned int)(c.r & 0xFF) << 16) |
		((unsigned int)(c.g & 0xFF) << 8) |
		((unsigned int)(c.b & 0xFF)));
}

bool	is_closed_door(char c)
{
	if (c == 'D')
		return (true);
	return (false);
}

bool	is_opened_door(char c)
{
	if (c == 'd')
		return (true);
	return (false);
}
