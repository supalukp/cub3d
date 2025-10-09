/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handle.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 17:59:49 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/09 08:57:11 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <X11/keysym.h>

int	handle_input(int keysym, t_game *game)
{
	if (keysym == XK_Escape)
	{
		free_data(game);
		exit(1);
	}
	return (0);
}
