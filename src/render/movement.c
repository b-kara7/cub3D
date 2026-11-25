/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:36:37 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/24 21:36:37 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* 1. Oyuncunun yeni konumunu kontrol eder, duvara çarpmıyorsa yürütür */
static void	move_player(t_project *data, double move_x, double move_y)
{
	double	new_x;
	double	new_y;

	new_x = data->actor.location_x + move_x;
	new_y = data->actor.location_y + move_y;
	if (data->plan.map[(int)data->actor.location_y][(int)new_x] != '1')
		data->actor.location_x = new_x;
	if (data->plan.map[(int)new_y][(int)data->actor.location_x] != '1')
		data->actor.location_y = new_y;
}

/* 2. Bakış yönünü ve kamera düzlemini 2D rotasyonla döndürür */
static void	rotate_player(t_project *data, double angle)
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

/* 3. Basılı olan tüm tuşlara göre hareketi ve dönüşü uygular */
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

/* 4. Tuşa basıldığında ilgili tuş bayrağını 1 yapar */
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

/* 5. Tuş bırakıldığında ilgili tuş bayrağını 0 yapar */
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