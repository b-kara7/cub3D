#include "cub3d.h"

void	texture_start(t_texture *texture)
{
	texture->file_path = NULL; /* Texture dosyasinin yolu */
	texture->image = NULL;     /* MLX goruntu nesnesi */
	texture->pixel_data = NULL; /* Piksel belleginin adresi */
	texture->width_x = 0;       /* Genislik: piksel */
	texture->height_y = 0;       /* Yukseklik: piksel */
	texture->pixel_bits = 0;   /* Piksel basina bit */
	texture->line_bytes = 0;   /* Satir basina byte */
	texture->byte_order = 0;   /* Byte sirasi */
}
