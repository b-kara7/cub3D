/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 13:45:58 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/20 13:45:58 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* 1. Işının açısını, yönünü ve haritadaki başlangıç karesini ayarlar */
static void	init_ray(t_project *data, int x)
{
	double	camera_x;

	camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
	data->ray.direction_x = data->actor.look_x
		+ data->actor.camera_plane_x * camera_x;
	data->ray.direction_y = data->actor.look_y
		+ data->actor.camera_plane_y * camera_x;
	data->ray.grid_x = (int)data->actor.location_x;
	data->ray.grid_y = (int)data->actor.location_y;
	data->ray.edge_gap_x = fabs(1.0 / data->ray.direction_x);
	data->ray.edge_gap_y = fabs(1.0 / data->ray.direction_y);
}

/* 2. Işının adım yönünü (+/-1) ve ilk çizgiye mesafesini ayarlar */
static void	set_step_and_dist(t_project *data)
{
	if (data->ray.direction_x < 0)
	{
		data->ray.step_x = -1;
		data->ray.next_edge_x = (data->actor.location_x - data->ray.grid_x)
			* data->ray.edge_gap_x;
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
		data->ray.next_edge_y = (data->actor.location_y - data->ray.grid_y)
			* data->ray.edge_gap_y;
	}
	else
	{
		data->ray.step_y = 1;
		data->ray.next_edge_y = (data->ray.grid_y + 1.0
            - data->actor.location_y) * data->ray.edge_gap_y;
	}
}

/* 3. DDA Algoritması: Duvara çarpana kadar ızgarada zıplar */
static void	ft_dda(t_project *data)
{
	int	hit;

	hit = 0;
	while (hit == 0)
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
		if (data->plan.map[data->ray.grid_y][data->ray.grid_x] == '1')
			hit = 1;
	}
	if (data->ray.hit_axis == 0)
		data->ray.wall_distance = data->ray.next_edge_x - data->ray.edge_gap_x;
	else
		data->ray.wall_distance = data->ray.next_edge_y - data->ray.edge_gap_y;
}

/* 4. Ana Döngü: Ekranın 800 sütununu sırayla hesaplayıp çizdirir */
void	raycast(t_project *data)
{
	int	x;

	x = 0;
	while (x < SCREEN_WIDTH)
	{
		init_ray(data, x);
		set_step_and_dist(data);
		ft_dda(data);
		draw_wall(data, x);
		x++;
	}
}