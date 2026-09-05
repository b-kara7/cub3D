#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <math.h>
# include "libft.h"
# include "mlx.h"

/* Duvar yonleri ve texture dizilerinin boyutu */

typedef enum e_wall
{
	WALL_NORTH,
	WALL_SOUTH,
	WALL_WEST,
	WALL_EAST,
	WALL_COUNT
}	t_wall;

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
	double	location_x; // oyuncunun yönü
	double	location_y;
	double	look_x; // Bakış yönü vektörünün bileşenleri; açı değeri değil.
	double	look_y;
	double	camera_plane_x; // Bakış yönüne dik, görüş genişliğini belirleyen kamera düzlemi vektörünün bileşenleri.
	double	camera_plane_y;
}	t_actor;

/* Gorunum ayarlari ve grafik kaynaklari */

typedef struct s_gfx
{
	char	*tex_path[WALL_COUNT];   /* Texture yolları */
	int		floor_color;            /* Zemin rengi */
	int		ceil_color;             /* Tavan rengi */
	void	*mlx;                   /* MLX bağlantısı */
	void	*win;                   /* Pencere */
	void	*img;                   /* Ekran görüntüsü */
	char	*pixels;                /* Ekran piksel belleği */
	int		bpp;                    /* Piksel başına bit */
	int		row_bytes;              /* Satır başına byte */
	int		endian;                 /* Byte sırası */
	void	*tex_img[WALL_COUNT];    /* Texture görüntüleri */
	char	*tex_pixels[WALL_COUNT]; /* Texture piksel bellekleri */
	int		tex_width[WALL_COUNT];  /* Texture genişlikleri */
	int		tex_height[WALL_COUNT]; /* Texture yükseklikleri */
	int		tex_bpp[WALL_COUNT];    /* Texture piksel bit sayıları */
	int		tex_row[WALL_COUNT];    /* Texture satır byte sayıları */
	int		tex_endian[WALL_COUNT]; /* Texture byte sıraları */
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

/* Projenin ana verileri */

typedef struct s_project
{
	t_plan	plan;   /* Harita ve boyutları */
	t_actor	actor;  /* Oyuncunun konumu, yönü ve kamera düzlemi */
	t_gfx	gfx;    /* Renkler, texture'lar ve MLX kaynakları */
	t_ray	ray;    /* İşlenen ışının hesapları */
}	t_project;

#endif