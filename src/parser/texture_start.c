/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_start.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:38:29 by bkara             #+#    #+#             */
/*   Updated: 2026/12/01 16:58:02 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	texture_start(t_texture *texture)
{
	texture->file_path = NULL;
	texture->image = NULL;
	texture->pixel_data = NULL;
	texture->width_x = 0;
	texture->height_y = 0;
	texture->pixel_bits = 0;
	texture->line_bytes = 0;
	texture->byte_order = 0;
}
