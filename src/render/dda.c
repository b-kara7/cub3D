/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:36:37 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 17:45:06 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_ray_steps(t_project *data)
{
	if (data->ray.direction_x < 0)
	{
		data->ray.step_x = -1;
		data->ray.next_edge_x = (data->actor.location_x
				- data->ray.grid_x) * data->ray.edge_gap_x;
	}
	else
	{
		data->ray.step_x = 1;
		data->ray.next_edge_x = (data->ray.grid_x + 1.0
				- data->actor.location_x) * data->ray.edge_gap_x;
	}
	if (data->ray.direction_y < 0)
	{
		data->ray.step_y = -1;
		data->ray.next_edge_y = (data->actor.location_y
				- data->ray.grid_y) * data->ray.edge_gap_y;
	}
	else
	{
		data->ray.step_y = 1;
		data->ray.next_edge_y = (data->ray.grid_y + 1.0
				- data->actor.location_y) * data->ray.edge_gap_y;
	}
}

static void	step_dda_ray(t_project *data)
{
	if (data->ray.next_edge_x < data->ray.next_edge_y)
	{
		data->ray.next_edge_x += data->ray.edge_gap_x;
		data->ray.grid_x += data->ray.step_x;
		data->ray.hit_axis = 0;
	}
	else
	{
		data->ray.next_edge_y += data->ray.edge_gap_y;
		data->ray.grid_y += data->ray.step_y;
		data->ray.hit_axis = 1;
	}
}

void	execute_dda(t_project *data)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		step_dda_ray(data);
		if (data->ray.grid_y < 0 || data->ray.grid_y >= data->plan.height
			|| data->ray.grid_x < 0 || data->ray.grid_x >= data->plan.width)
			hit = 1;
		else if (data->plan.map[data->ray.grid_y][data->ray.grid_x] == '1')
			hit = 1;
	}
	if (data->ray.hit_axis == 0)
		data->ray.wall_distance = data->ray.next_edge_x - data->ray.edge_gap_x;
	else
		data->ray.wall_distance = data->ray.next_edge_y - data->ray.edge_gap_y;
}
