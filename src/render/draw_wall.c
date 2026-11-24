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

/* 1. Işının açısına göre Kuzey/Güney/Doğu/Batı dokusunu seçer */
static t_texture	*get_texture(t_project *data)
{
	if (data->ray.hit_axis == 0)
	{
		if (data->ray.direction_x > 0)
			return (&data->gfx.west);
		return (&data->gfx.east);
	}
	if (data->ray.direction_y > 0)
		return (&data->gfx.north);
	return (&data->gfx.south);
}

/* 2. Duvarın ekranda başlayacağı ve biteceği tavan/taban piksellerini bulur */
static void	calculate_wall_bounds(t_project *data, int line_h)
{
	data->ray.draw_top = -line_h / 2 + SCREEN_HEIGHT / 2;
	if (data->ray.draw_top < 0)
		data->ray.draw_top = 0;
	data->ray.draw_bottom = line_h / 2 + SCREEN_HEIGHT / 2;
	if (data->ray.draw_bottom >= SCREEN_HEIGHT)
		data->ray.draw_bottom = SCREEN_HEIGHT - 1;
}

/* 3. Işının duvarda tam olarak hangi noktaya çarptığını bulur (0.0 - 1.0 arası) */
static double	get_wall_x(t_project *data)
{
	double	wall_x;

	if (data->ray.hit_axis == 0)
		wall_x = data->actor.location_y
			+ data->ray.wall_distance * data->ray.direction_y;
	else
		wall_x = data->actor.location_x
			+ data->ray.wall_distance * data->ray.direction_x;
	wall_x -= floor(wall_x);
	return (wall_x);
}

/* 4. Dokudaki dikey renk şeridini ekran tamponuna tek tek boyar */
static void	paint_wall_stripe(t_project *data, int x, t_texture *tex, int line_h)
{
	int	tex_x;
	int	tex_y;
	int	y;

	tex_x = (int)(get_wall_x(data) * (double)tex->width_x);
	y = data->ray.draw_top;
	while (y <= data->ray.draw_bottom)
	{
		tex_y = (int)((y - SCREEN_HEIGHT / 2.0 + line_h / 2.0)
				* tex->height_y / line_h);
		if (tex_y >= 0 && tex_y < tex->height_y
			&& tex_x >= 0 && tex_x < tex->width_x)
			pixel_put(&data->gfx, x, y, *(unsigned int *)(tex->pixel_data
					+ (tex_y * tex->line_bytes
						+ tex_x * (tex->pixel_bits / 8))));
		y++;
	}
}

/* 5. Bir duvar sütununun tüm çizim adımlarını bir araya getirir */
void	draw_wall(t_project *data, int x)
{
	int			line_h;
	t_texture	*tex;

	line_h = (int)(SCREEN_HEIGHT / data->ray.wall_distance);
	calculate_wall_bounds(data, line_h);
	tex = get_texture(data);
	paint_wall_stripe(data, x, tex, line_h);
}