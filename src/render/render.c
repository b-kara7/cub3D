/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:56:22 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/19 15:56:22 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#include "cub3d.h"

void	pixel_put(t_gfx *gfx, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
		return ;
	dst = gfx->pixels + (y * gfx->row_bytes + x * (gfx->bpp / 8));
	*(unsigned int *)dst = color;
}

int	render_frame(t_project *data)
{
	handle_movement(data);
	render_background(data);
	raycast(data);
	mlx_put_image_to_window(data->gfx.mlx, data->gfx.win, data->gfx.img, 0, 0);
	return (0);
}