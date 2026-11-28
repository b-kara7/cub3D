/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_mlx_setup.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:38:14 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 14:38:17 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_window(t_project *data)
{
	clear_graphics(data);
	clear_parser(data);
	exit(0);
	return (0);
}

static int	init_window(t_project *data)
{
	data->gfx.mlx = mlx_init();
	if (!data->gfx.mlx)
		return (report_error("MLX initialization failed."));
	if (validate_textures(data))
		return (1);
	data->gfx.win = mlx_new_window(data->gfx.mlx,
			SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!data->gfx.win)
		return (report_error("Window creation failed."));
	data->gfx.img = mlx_new_image(data->gfx.mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!data->gfx.img)
		return (report_error("Screen image buffer creation failed."));
	data->gfx.pixels = mlx_get_data_addr(data->gfx.img, &data->gfx.bpp,
			&data->gfx.row_bytes, &data->gfx.endian);
	return (0);
}

void	start_game(t_project *data)
{
	if (init_window(data))
	{
		clear_graphics(data);
		clear_parser(data);
		exit(1);
	}
	mlx_hook(data->gfx.win, ON_KEYDOWN, (1L << 0), key_press, data);
	mlx_hook(data->gfx.win, ON_KEYUP, (1L << 1), key_release, data);
	mlx_hook(data->gfx.win, ON_DESTROY, 0, close_window, data);
	mlx_loop_hook(data->gfx.mlx, render_frame, data);
	mlx_loop(data->gfx.mlx);
}
