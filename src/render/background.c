/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   background.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 15:56:22 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 17:41:25 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	fill_ceiling(t_project *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < SCREEN_HEIGHT / 2)
	{
		x = 0;
		while (x < SCREEN_WIDTH)
		{
			pixel_put(&data->gfx, x, y, data->gfx.ceil_color);
			x++;
		}
		y++;
	}
}

static void	fill_floor(t_project *data)
{
	int	x;
	int	y;

	y = SCREEN_HEIGHT / 2;
	while (y < SCREEN_HEIGHT)
	{
		x = 0;
		while (x < SCREEN_WIDTH)
		{
			pixel_put(&data->gfx, x, y, data->gfx.floor_color);
			x++;
		}
		y++;
	}
}

void	render_background(t_project *data)
{
	fill_ceiling(data);
	fill_floor(data);
}
