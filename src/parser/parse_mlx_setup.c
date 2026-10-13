#include "cub3d.h"

/* Çarpı (X) butonuna veya ESC'ye basılınca çalışacak temiz çıkış */
int	close_window(t_project *data)
{
	clear_parser(data);
	if (data->gfx.win)
		mlx_destroy_window(data->gfx.mlx, data->gfx.win);
	exit(0);
	return (0);
}

/* Klavyeden bir tuşa basıldığında tetiklenir (Mac için ESC = 53) */
int	key_press(int keycode, t_project *data)
{
	if (keycode == 53)
		close_window(data);
	return (0);
}

/* MLX'i başlatıp programı açık tutan ana döngü */
void	start_game(t_project *data)
{
	data->gfx.mlx = mlx_init();
	if (!data->gfx.mlx)
	{
		report_error("MLX initialization failed.");
		clear_parser(data);
		exit(1);
	}
	/* 800x600 boyutlarında bir pencere oluşturuyoruz */
	data->gfx.win = mlx_new_window(data->gfx.mlx, 800, 600, "cub3D");
	if (!data->gfx.win)
	{
		report_error("Window creation failed.");
		clear_parser(data);
		exit(1);
	}
	/* Olay dinleyicileri (Hook) bağlıyoruz */
	mlx_hook(data->gfx.win, 2, 1L << 0, key_press, data); // 2 = KeyPress
	mlx_hook(data->gfx.win, 17, 1L << 2, close_window, data); // 17 = DestroyNotify (Çarpı)
	
	/* Pencereyi açık tutan sonsuz döngü */
	mlx_loop(data->gfx.mlx);
}