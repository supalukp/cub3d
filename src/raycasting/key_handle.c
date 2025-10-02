/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/02 18:00:00 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycasting.h"

int handle_input(int keysym, t_data *data)
{
    if (keysym == XK_Escape)
    {
        free_data(data);
        exit(1);
    }
    return (0);
}
