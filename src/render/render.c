/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:56:22 by sdadak            #+#    #+#             */
/*   Updated: 2026/11/19 15:56:22 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void    pixel_put(t_gfx *gfx, int x, int y, int color)
{
    char    *dst;

    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
        return ;
    dst = gfx->pixels + (y * gfx->row_bytes + x * (gfx->bpp / 8));
    *(unsigned int *)dst = color;
}

static void draw_floor_ceiling(t_project *data)
{
    int x;
    int y;

    y = 0;
    while (y < SCREEN_HEIGHT)
    {
        x = 0;
        while (x < SCREEN_WIDTH)
        {
            if (y < SCREEN_HEIGHT / 2)
                pixel_put(&data->gfx, x, y, data->gfx.ceil_color);
            else
                pixel_put(&data->gfx, x, y, data->gfx.floor_color);
            x++;
        }
        y++;
    }
}

int render_frame(t_project *data)
{
    handle_movement(data);
    draw_floor_ceiling(data);
    raycast(data);
    mlx_put_image_to_window(data->gfx.mlx, data->gfx.win, data->gfx.img, 0, 0);
    return (0);
}