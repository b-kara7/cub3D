/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 19:35:01 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/24 19:35:01 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#include "cub3d.h"

static void	calc_wall_limits(t_project *data, int line_h)
{
	data->ray.draw_top = -line_h / 2 + SCREEN_HEIGHT / 2;
	if (data->ray.draw_top < 0)
		data->ray.draw_top = 0;
	data->ray.draw_bottom = line_h / 2 + SCREEN_HEIGHT / 2;
	if (data->ray.draw_bottom >= SCREEN_HEIGHT)
		data->ray.draw_bottom = SCREEN_HEIGHT - 1;
}

static void	draw_wall_stripe(t_project *data, int x, t_texture *tex, int line_h)
{
	int				y;
	int				tex_x;
	int				tex_y;
	unsigned int	color;

	tex_x = calc_tex_col(data, tex);
	y = data->ray.draw_top;
	while (y <= data->ray.draw_bottom)
	{
		tex_y = (int)((y - SCREEN_HEIGHT / 2.0 + line_h / 2.0)
				* tex->height_y / line_h);
		if (tex_y >= 0 && tex_y < tex->height_y
			&& tex_x >= 0 && tex_x < tex->width_x)
		{
			color = *(unsigned int *)(tex->pixel_data
					+ (tex_y * tex->line_bytes + tex_x * (tex->pixel_bits / 8)));
			pixel_put(&data->gfx, x, y, color);
		}
		y++;
	}
}

void	draw_wall(t_project *data, int x)
{
	int			line_h;
	t_texture	*tex;

	if (data->ray.wall_distance < 0.05)
		data->ray.wall_distance = 0.05;
	line_h = (int)(SCREEN_HEIGHT / data->ray.wall_distance);
	calc_wall_limits(data, line_h);
	tex = get_wall_texture(data);
	draw_wall_stripe(data, x, tex, line_h);
}