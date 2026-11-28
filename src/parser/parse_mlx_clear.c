/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_mlx_clear.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:38:06 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 14:38:08 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	clear_texture_image(t_gfx *gfx, t_texture *texture)
{
	if (texture->image && gfx->mlx)
		mlx_destroy_image(gfx->mlx, texture->image);
	texture->image = NULL;
	texture->pixel_data = NULL;
}

static void	clear_mlx_context(t_gfx *gfx)
{
	if (gfx->mlx)
		mlx_destroy_display(gfx->mlx);
	free(gfx->mlx);
	gfx->mlx = NULL;
}

void	clear_graphics(t_project *data)
{
	t_gfx	*gfx;

	if (!data)
		return ;
	gfx = &data->gfx;
	clear_texture_image(gfx, &gfx->north);
	clear_texture_image(gfx, &gfx->south);
	clear_texture_image(gfx, &gfx->west);
	clear_texture_image(gfx, &gfx->east);
	if (gfx->img && gfx->mlx)
		mlx_destroy_image(gfx->mlx, gfx->img);
	if (gfx->win && gfx->mlx)
		mlx_destroy_window(gfx->mlx, gfx->win);
	clear_mlx_context(gfx);
	gfx->win = NULL;
	gfx->img = NULL;
	gfx->pixels = NULL;
}
