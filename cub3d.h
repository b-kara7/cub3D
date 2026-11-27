#ifndef CUB3D_H
# define CUB3D_H

# define READ_CONFIG 0
# define READ_MAP 1
# define MAP_FINISHED 2
# define CAMERA_PLANE_LENGTH 0.66
# define SCREEN_WIDTH 800
# define SCREEN_HEIGHT 600

/* Hız Ayarları */
# define MOVE_SPEED 0.01
# define ROT_SPEED 0.01
/* Klavye Tuş Kodları */
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define ON_KEYDOWN 2
# define ON_KEYUP 3
# define ON_DESTROY 17

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <math.h>
# include "libft.h"
# include "mlx.h"



/* Harita verileri */

typedef struct s_plan
{
    char    **map;
    int     width; // sütun sayısı
    int     height; // satır sayısı
}   t_plan;

/* Oyuncu ve kamera verileri */

typedef struct s_actor
{
	double	location_x; // oyuncunun konumu
	double	location_y;
	double	look_x; // Bakış yönü vektörünün bileşenleri; açı değeri değil.
	double	look_y;
	double	camera_plane_x; // Bakış yönüne dik, görüş genişliğini belirleyen kamera düzlemi vektörünün bileşenleri.
	double	camera_plane_y;
}	t_actor;

/* Gorunum ayarlari ve grafik kaynaklari */

typedef struct s_texture
{
	char	*file_path;
	void	*image;
	char	*pixel_data;
	int		width_x;
	int		height_y;
	int		pixel_bits;
	int		line_bytes;
	int		byte_order;
}	t_texture;

typedef struct s_gfx
{
	t_texture	north;
	t_texture	south;
	t_texture	west;
	t_texture	east;
	int			floor_color;
	int			ceil_color;
	void		*mlx;
	void		*win;
	void		*img;
	char		*pixels;
	int			bpp;
	int			row_bytes;
	int			endian;
}	t_gfx;


/* Tek bir isinin DDA ve cizim verileri */

typedef struct s_ray
{
	double	direction_x;    /* Işının x yönü */
	double	direction_y;    /* Işının y yönü */
	int		grid_x;         /* Kontrol edilen harita sütunu */
	int		grid_y;         /* Kontrol edilen harita satırı */
	double	next_edge_x;    /* Sonraki x sınırına ulaşma parametresi */
	double	next_edge_y;    /* Sonraki y sınırına ulaşma parametresi */
	double	edge_gap_x;     /* X sınırları arasındaki parametre artışı */
	double	edge_gap_y;     /* Y sınırları arasındaki parametre artışı */
	double	wall_distance;  /* Kamera düzlemine dik duvar uzaklığı */
	int		step_x;         /* X hücre adımı: -1 veya +1 */
	int		step_y;         /* Y hücre adımı: -1 veya +1 */
	int		hit_axis;       /* Çarpılan sınırın ekseni: 0 = x, 1 = y */
	int		draw_top;       /* Duvar sütununun ekrandaki üst sınırı */
	int		draw_bottom;    /* Duvar sütununun ekrandaki alt sınırı */
}	t_ray;

typedef struct s_keys
{
	int	w;
	int	s;
	int	a;
	int	d;
	int	left;
	int	right;
}	t_keys;

/* Projenin ana verileri */

typedef struct s_project
{
	t_plan	plan;   /* Harita ve boyutları */
	t_actor	actor;  /* Oyuncunun konumu, yönü ve kamera düzlemi */
	t_gfx	gfx;    /* Renkler, texture'lar ve MLX kaynakları */
	t_ray	ray;    /* İşlenen ışının hesapları */
	t_keys	keys;
}	t_project;


void	texture_start(t_texture *texture);
int	parse_file(t_project *data, char *filename);
int	parse_config_line(t_project *data, char *line);
int	store_map_line(t_project *data, char *line);
int	config_matches(char *line, char *name);
int	config_complete(t_project *data);
int	is_map_row(char *line);
int		check_args(int argc, char **argv);
void	init_project(t_project *data);
int		parse_color_value(char *value, int *out);
int		check_args(int argc, char **argv);
int		parse_file(t_project *data, char *filename);
int		store_map_line(t_project *data, char *line);
void	clear_parser(t_project *data);
int	report_error(char *message);
int	pad_map(t_plan *plan);
int	check_player_count(t_plan *plan);
int	find_player_pos(t_plan *plan, int *y_out, int *x_out);
int	init_player(t_project *data);
void	set_player_direction(t_actor *actor, char direction);
int	check_map_closed(t_project *data);
int		close_window(t_project *data);
int		key_press(int keycode, t_project *data);
void	start_game(t_project *data);
int	validate_textures(t_project *data);
int	check_texture_files(t_project *data);
void	clear_graphics(t_project *data);

void		pixel_put(t_gfx *gfx, int x, int y, int color);
int			render_frame(t_project *data);
void		render_background(t_project *data);
void		raycast(t_project *data);
void		set_ray_steps(t_project *data);
void		execute_dda(t_project *data);
void		draw_wall(t_project *data, int x);
t_texture	*get_wall_texture(t_project *data);
int			calc_tex_col(t_project *data, t_texture *tex);
void		handle_movement(t_project *data);
void		move_player(t_project *data, double delta_x, double delta_y);
void		rotate_player(t_project *data, double angle);
int			key_press(int keycode, t_project *data);
int			key_release(int keycode, t_project *data);


#endif
