/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 20:50:00 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 15:58:50 by spunyapr         ###   ########.fr       */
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

t_color	convert_to_rgb(unsigned int hex_color)
{
	t_color	color;

	color.b = hex_color & 0xFF;
	color.g = (hex_color >> 8) & 0xFF;
	color.r = (hex_color >> 16) & 0xFF;
	return (color);
}

unsigned int	color_with_shadow(unsigned int tex_hex,
	unsigned int shadow_hex, double factor)
{
	t_color	tex_rgb;
	t_color	shadow_rgb;

	tex_rgb = convert_to_rgb(tex_hex);
	shadow_rgb = convert_to_rgb(shadow_hex);
	tex_rgb.r = fmin(fmax((tex_rgb.r * factor)
				+ (shadow_rgb.r * (1 - factor)), 0), 255);
	tex_rgb.g = fmin(fmax((tex_rgb.g * factor)
				+ (shadow_rgb.g * (1 - factor)), 0), 255);
	tex_rgb.b = fmin(fmax((tex_rgb.b * factor)
				+ (shadow_rgb.b * (1 - factor)), 0), 255);
	return (rgb_to_hex(tex_rgb));
}
