/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_colors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:18:37 by eelissal          #+#    #+#             */
/*   Updated: 2025/11/24 11:42:43 by eelissal         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_bonus.h"

static int	get_each_color(char *nb, t_color *rgb, int *i, char *id)
{
	int	color;

	if (*i != 0)
	{
		color = ft_atoi(nb);
		if (color > 255 || color < 0)
			return (display_err(COLOR_NB_ERROR, id));
		ft_memset(nb, '\0', *i);
		if (rgb->r == ERROR)
			rgb->r = color;
		else if (rgb->g == ERROR)
			rgb->g = color;
		else if (rgb->b == ERROR)
			rgb->b = color;
		else
			return (display_err(COLOR_VALUE_ERROR, id));
		*i = 0;
	}
	return (SUCCESS);
}

static int	copy_digits(char nb[4], int *i, char c, char *id)
{
	if (ft_isdigit(c))
	{
		if (*i == 3)
			return (display_err(COLOR_NB_ERROR, id));
		nb[*i] = c;
		(*i)++;
	}
	else
		return (display_err(COLOR_INVALID_CHAR, id));
	return (SUCCESS);
}

static int	handle_space_with_nb(int fd, char *id, char nb[4], char *c)
{
	char	tmp;

	tmp = *c;
	if (tmp == ' ')
	{
		while (nb[0])
		{
			if (read_bytes(fd, &tmp) == ERROR)
				return (display_err(READ_ERROR, id));
			if (tmp == ',' || tmp == '\n' || tmp == '\0')
				break ;
			else if (tmp != ' ')
				return (display_err(SPACE_IN_NB, id));
		}
	}
	*c = tmp;
	return (SUCCESS);
}

static int	handle_commas(t_color *rgb, char nb[4], int *index, char *id)
{
	int	i;

	i = *index;
	if (!nb[0])
		return (display_err(COMMA_MISPLACED, id));
	if (get_each_color(nb, rgb, &i, id) == ERROR)
		return (ERROR);
	if (!nb[0] && rgb->b != ERROR)
		return (display_err(COMMA_MISPLACED, id));
	*index = i;
	return (SUCCESS);
}

int	get_color(t_color *rgb, char c, int fd, char *id)
{
	int		i;
	char	nb[4];

	i = 0;
	ft_memset(nb, '\0', 4);
	while (true)
	{
		if (read_bytes(fd, &c) == ERROR)
			return (display_err(READ_ERROR, id));
		if (handle_space_with_nb(fd, id, nb, &c) == ERROR)
			return (ERROR);
		if (c == ' ')
			continue ;
		if (c == ',')
		{
			if (handle_commas(rgb, nb, &i, id) == ERROR)
				return (ERROR);
			continue ;
		}
		if (c == '\n' || c == '\0')
			return (get_each_color(nb, rgb, &i, id));
		if (copy_digits(nb, &i, c, id) == ERROR)
			return (ERROR);
	}
	return (SUCCESS);
}
