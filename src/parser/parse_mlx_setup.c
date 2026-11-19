#include "cub3d.h"
#include <X11/keysym.h>
#include <X11/X.h>

int	close_window(t_project *data)
{
	clear_graphics(data);
	clear_parser(data);
	exit(0);
	return (0);
}

int	key_press(int keycode, t_project *data)
{
	if (keycode == XK_Escape)
		close_window(data);
	return (0);
}

static int	init_window(t_project *data)
{
	data->gfx.mlx = mlx_init();
	if (!data->gfx.mlx)
		return (report_error("MLX initialization failed."));
	if (validate_textures(data))
		return (1);
	data->gfx.win = mlx_new_window(data->gfx.mlx, 800, 600, "cub3D");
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
	render_frame(data);
	mlx_hook(data->gfx.win, KeyPress, KeyPressMask, key_press, data);
	mlx_hook(data->gfx.win, DestroyNotify, NoEventMask, close_window, data);
	mlx_loop(data->gfx.mlx);
}
