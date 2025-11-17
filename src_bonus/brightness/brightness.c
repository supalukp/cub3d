/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   brightness.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 20:50:00 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/17 16:25:09 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

double	calculate_brightness_factor(double distance_to_wall,
	double max_distance)
{
	double	factor;

	factor = (max_distance - distance_to_wall) / max_distance;
	if (factor > 1)
		return (1);
	else if (factor < 0)
		return (0);
	return (factor);
}

unsigned int	color_with_brightness(unsigned int color, double factor)
{
	unsigned int	ret;
	unsigned int	r;
	unsigned int	g;
	unsigned int	b;

	r = ((color >> 16) & 0xFF) * factor;
	g = ((color >> 8) & 0xFF) * factor;
	b = (color & 0xFF) * factor;
	ret = (r << 16) | (g << 8) | b;
	return (ret);
}
