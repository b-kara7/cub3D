/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_clear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:36:59 by bkara             #+#    #+#             */
/*   Updated: 2026/12/01 16:56:35 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	clear_map(t_plan *plan)
{
	int	i;

	if (!plan)
		return ;
	i = 0;
	while (plan->map && plan->map[i])
	{
		free(plan->map[i]);
		i++;
	}
	free(plan->map);
	plan->map = NULL;
	plan->width = 0;
	plan->height = 0;
}

static void	clear_texture_path(t_texture *texture)
{
	if (!texture)
		return ;
	free(texture->file_path);
	texture->file_path = NULL;
}

void	clear_parser(t_project *data)
{
	if (!data)
		return ;
	clear_map(&data->plan);
	clear_texture_path(&data->gfx.north);
	clear_texture_path(&data->gfx.south);
	clear_texture_path(&data->gfx.west);
	clear_texture_path(&data->gfx.east);
	data->gfx.floor_color = -1;
	data->gfx.ceil_color = -1;
}
