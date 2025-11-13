/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 20:50:00 by spunyapr          #+#    #+#             */
/*   Updated: 2025/11/13 04:33:04 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting_bonus.h"

/* 
    NOTE
    - calculate brightness factor
    - struct color -> use from parsing t_color
    {
        r;
        g;
        b;
    }
    - convert color from texture to r g b struct
    - set fog color in rgb
    - modify color by take % of factor (tex_color->r * factor) + (fog_color->r * (1 - factor))
    - pixel put new color
 */

double  calculate_brightness_factor(double distance_to_wall, double max_distance)
{
    double  factor;

    factor = (max_distance - distance_to_wall) / max_distance;
    if (factor > 1)
        return (1);
    else if (factor < 0)
        return (0);
    return (factor);
}

t_color convert_to_rgb(unsigned int hex_color)
{
    t_color color;
    
    color.b = hex_color & 0xFF;
    color.g = (hex_color >> 8) & 0xFF;
    color.r = (hex_color >> 16) & 0xFF;
    return (color);
}

unsigned int modify_color_opacity(t_color tex_color, int shadow_color, double factor)
{
    t_color shadow;

    shadow = convert_to_rgb(shadow_color);
    tex_color.r  = fmin(fmax((tex_color.r * factor) + (shadow.r * (1 - factor)), 0), 255);
    tex_color.g  = fmin(fmax((tex_color.g * factor) + (shadow.g * (1 - factor)), 0), 255);
    tex_color.b  = fmin(fmax((tex_color.b * factor) + (shadow.b * (1 - factor)), 0), 255);
    return (rgb_to_hex(tex_color));
}
