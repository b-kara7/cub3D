/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:36:37 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 17:48:22 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	move_axis_x(t_project *data, double delta_x)
{
	double	margin;

	if (delta_x > 0)
		margin = 0.2;
	else
		margin = -0.2;
	if (data->plan.map[(int)data->actor.location_y]
		[(int)(data->actor.location_x + delta_x + margin)] != '1')
		data->actor.location_x += delta_x;
}

static void	move_axis_y(t_project *data, double delta_y)
{
	double	margin;

	if (delta_y > 0)
		margin = 0.2;
	else
		margin = -0.2;
	if (data->plan.map[(int)(data->actor.location_y + delta_y + margin)]
		[(int)data->actor.location_x] != '1')
		data->actor.location_y += delta_y;
}

void	move_player(t_project *data, double delta_x, double delta_y)
{
	move_axis_x(data, delta_x);
	move_axis_y(data, delta_y);
}

void	handle_movement(t_project *data)
{
	if (data->keys.w)
		move_player(data, data->actor.look_x * MOVE_SPEED,
			data->actor.look_y * MOVE_SPEED);
	if (data->keys.s)
		move_player(data, -data->actor.look_x * MOVE_SPEED,
			-data->actor.look_y * MOVE_SPEED);
	if (data->keys.a)
		move_player(data, data->actor.look_y * MOVE_SPEED,
			-data->actor.look_x * MOVE_SPEED);
	if (data->keys.d)
		move_player(data, -data->actor.look_y * MOVE_SPEED,
			data->actor.look_x * MOVE_SPEED);
	if (data->keys.left)
		rotate_player(data, -ROT_SPEED);
	if (data->keys.right)
		rotate_player(data, ROT_SPEED);
}
