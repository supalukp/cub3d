/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/07 14:18:10 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <X11/keysym.h>

int handle_input(int keysym, t_data *data)
{
    if (keysym == XK_Escape)
    {
        free_data(data);
        exit(1);
    }
    return (0);
}
