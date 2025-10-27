/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_elsa.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:48:47 by spunyapr          #+#    #+#             */
/*   Updated: 2025/10/27 16:54:42 by spunyapr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdbool.h>
#include "raycasting.h"

void	display_string(char *id, char *s)
{
	if (!id)
		ft_printf("%s\n", s);
	else
		ft_printf("%s: %s\n", id, s);
}

bool	display_err(char *error, char *id)
{
	ft_printf("Error: ");
	display_string(id, error);
	return (ERROR);
}
