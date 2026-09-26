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

void	init_project(t_project *data)
{
	init_plan(&data->plan);
	init_actor(&data->actor);
	init_gfx(&data->gfx);
}