/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_project.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: betul <betul@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:34:31 by bkara             #+#    #+#             */
/*   Updated: 2026/11/29 22:06:14 by betul            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_gfx(t_gfx *gfx)
{
	texture_start(&gfx->north);
	texture_start(&gfx->south);
	texture_start(&gfx->west);
	texture_start(&gfx->east);
	gfx->floor_color = -1;
	gfx->ceil_color = -1;
	gfx->mlx = NULL;
	gfx->win = NULL;
	gfx->img = NULL;
	gfx->pixels = NULL;
	gfx->bpp = 0;
	gfx->row_bytes = 0;
	gfx->endian = 0;
}

static void	init_plan(t_plan *plan)
{
	plan->map = NULL;
	plan->width = 0;
	plan->height = 0;
}

static void	init_actor(t_actor *actor)
{
	actor->location_x = 0;
	actor->location_y = 0;
	actor->look_x = 0;
	actor->look_y = 0;
	actor->camera_plane_x = 0;
	actor->camera_plane_y = 0;
}

void	 init_project(t_project *data)
{
	init_plan(&data->plan);
	init_actor(&data->actor);
	init_gfx(&data->gfx);
	ft_bzero(&data->keys, sizeof(t_keys));
}

void	set_player_direction(t_actor *actor, char direction)
{
	actor->look_x = 0;
	actor->look_y = 0;
	if (direction == 'N')
		actor->look_y = -1;
	else if (direction == 'S')
		actor->look_y = 1;
	else if (direction == 'E')
		actor->look_x = 1;
	else if (direction == 'W')
		actor->look_x = -1;
	actor->camera_plane_x = -actor->look_y * CAMERA_PLANE_LENGTH;
	actor->camera_plane_y = actor->look_x * CAMERA_PLANE_LENGTH;
}
