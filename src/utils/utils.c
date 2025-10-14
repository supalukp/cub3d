/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 19:18:37 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/14 18:27:42 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	display_array(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
	{
		ft_printf("-%s-\n", array[i]);
		i++;
	}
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
