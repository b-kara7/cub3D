/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:35:01 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/28 17:48:13 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_player(t_project *data, double angle)
{
	double	old_look_x;
	double	old_plane_x;

	old_look_x = data->actor.look_x;
	data->actor.look_x = data->actor.look_x * cos(angle)
		- data->actor.look_y * sin(angle);
	data->actor.look_y = old_look_x * sin(angle)
		+ data->actor.look_y * cos(angle);
	old_plane_x = data->actor.camera_plane_x;
	data->actor.camera_plane_x = data->actor.camera_plane_x * cos(angle)
		- data->actor.camera_plane_y * sin(angle);
	data->actor.camera_plane_y = old_plane_x * sin(angle)
		+ data->actor.camera_plane_y * cos(angle);
}

int	key_press(int keycode, t_project *data)
{
	if (keycode == KEY_ESC)
		close_window(data);
	if (keycode == KEY_W)
		data->keys.w = 1;
	if (keycode == KEY_S)
		data->keys.s = 1;
	if (keycode == KEY_A)
		data->keys.a = 1;
	if (keycode == KEY_D)
		data->keys.d = 1;
	if (keycode == KEY_LEFT)
		data->keys.left = 1;
	if (keycode == KEY_RIGHT)
		data->keys.right = 1;
	return (0);
}

int	key_release(int keycode, t_project *data)
{
	if (keycode == KEY_W)
		data->keys.w = 0;
	if (keycode == KEY_S)
		data->keys.s = 0;
	if (keycode == KEY_A)
		data->keys.a = 0;
	if (keycode == KEY_D)
		data->keys.d = 0;
	if (keycode == KEY_LEFT)
		data->keys.left = 0;
	if (keycode == KEY_RIGHT)
		data->keys.right = 0;
	return (0);
}
