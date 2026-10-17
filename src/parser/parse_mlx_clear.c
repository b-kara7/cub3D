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
#ifdef __linux__
	if (gfx->mlx)
		mlx_destroy_display(gfx->mlx);
#endif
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
