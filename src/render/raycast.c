/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 13:45:58 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 20:26:03 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_ray(t_project *data, int x)
{
	double	cam_x;

	cam_x = 2.0 * x / (double)SCREEN_WIDTH - 1.0;
	data->ray.direction_x = data->actor.look_x
		+ data->actor.camera_plane_x * cam_x;
	data->ray.direction_y = data->actor.look_y
		+ data->actor.camera_plane_y * cam_x;
	data->ray.grid_x = (int)data->actor.location_x;
	data->ray.grid_y = (int)data->actor.location_y;
	if (data->ray.direction_x == 0)
		data->ray.edge_gap_x = 1e30;
	else
		data->ray.edge_gap_x = fabs(1.0 / data->ray.direction_x);
	if (data->ray.direction_y == 0)
		data->ray.edge_gap_y = 1e30;
	else
		data->ray.edge_gap_y = fabs(1.0 / data->ray.direction_y);
}

void	raycast(t_project *data)
{
	int	x;

	x = 0;
	while (x < SCREEN_WIDTH)
	{
		init_ray(data, x);
		set_ray_steps(data);
		execute_dda(data);
		draw_wall(data, x);
		x++;
	}
}
