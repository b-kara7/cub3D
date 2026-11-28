/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: betul <betul@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:36:37 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 18:38:33 by betul            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_texture	*get_wall_texture(t_project *data)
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

int	calc_tex_col(t_project *data, t_texture *tex)
{
	double	wall_x;
	int		tex_x;

	if (data->ray.hit_axis == 0)
		wall_x = data->actor.location_y
			+ data->ray.wall_distance * data->ray.direction_y;
	else
		wall_x = data->actor.location_x
			+ data->ray.wall_distance * data->ray.direction_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * (double)tex->width_x);
	if (data->ray.hit_axis == 0 && data->ray.direction_x > 0)
		tex_x = tex->width_x - tex_x - 1;
	if (data->ray.hit_axis == 1 && data->ray.direction_y < 0)
		tex_x = tex->width_x - tex_x - 1;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= tex->width_x)
		tex_x = tex->width_x - 1;
	return (tex_x);
}