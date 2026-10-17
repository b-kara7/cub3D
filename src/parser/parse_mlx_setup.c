#include "cub3d.h"

int	close_window(t_project *data)
{
	clear_graphics(data);
	clear_parser(data);
	exit(0);
	return (0);
}

int	key_press(int keycode, t_project *data)
{
	if (keycode == 53)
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
	mlx_hook(data->gfx.win, 2, 1L << 0, key_press, data);
	mlx_hook(data->gfx.win, 17, 1L << 2, close_window, data);
	mlx_loop(data->gfx.mlx);
}
