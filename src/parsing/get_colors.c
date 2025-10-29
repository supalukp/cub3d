/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_colors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:18:37 by eelissal          #+#    #+#             */
/*   Updated: 2025/10/29 16:20:21 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	init_colors(t_color *ceiling, t_color *floor)
{
	ceiling->r = -1;
	ceiling->g = -1;
	ceiling->b = -1;
	floor->r = -1;
	floor->g = -1;
	floor->b = -1;
}

static int	get_each_color(char *nb, t_color *rgb, int *i, char id)
{
	int	color;

	if (*i != 0)
	{
		color = ft_atoi(nb);
		ft_memset(nb, '\0', *i);
		if (rgb->r == -1)
			rgb->r = color;
		else if (rgb->g == -1)
			rgb->g = color;
		else if (rgb->b == -1)
			rgb->b = color;
		else
			return (display_err(COLOR_VALUE_ERROR, &id));
		*i = 0;
	}
	return (SUCCESS);
}

static int	copy_digits(char nb[4], int *i, char c, char *id)
{
	if (ft_isdigit(c))
	{
		if (*i == 2)
			return (display_err(COLOR_NB_ERROR, id));
		nb[*i] = c;
		(*i)++;
	}
	else
		return (display_err(COLOR_INVALID_CHAR, id));
	return (SUCCESS);
}

int	get_color(t_color *rgb, char c, int fd, char id)
{
	int		i;
	char	nb[4];

	i = 0;
	ft_memset(nb, '\0', 4);
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (ERROR);
		if (c == ' ')
		{
			if (nb[0])
				return (display_err(SPACE_IN_NB, &id));
			continue ;
		}
		if (c == ',' || c == '\n')
		{
			if (c == ',' && rgb->b != -1)
				return (display_err(COMMA_END_ERROR, &id));
			if (get_each_color(nb, rgb, &i, id) == ERROR)
				return (ERROR);
			if (c == '\n')
				break ;
			continue ;
		}
		if (copy_digits(nb, &i, c, &id) == ERROR)
			return (ERROR);
	}
	return (SUCCESS);
}
