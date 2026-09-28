#include "cub3d.h"

static void	clear_map(t_plan *plan)
{
	int	i;

	if (!plan)
		return ;
	i = 0;
	while (plan->map && plan->map[i])
	{
		free(plan->map[i]); // her satırın belleği
		i++;
	}
	free(plan->map); // satırların adresini tutan diziyi serbest bırak
	plan->map = NULL;
	plan->width = 0;
	plan->height = 0;
}

static void	clear_texture_path(t_texture *texture)
{
	if (!texture)
		return ;
	free(texture->file_path); //config okurken oluşturduğumuz dosya yolu metninin belleğini bırakıyor.
	texture->file_path = NULL;
}

void	clear_parser(t_project *data)
{
	if (!data) // değişkenin kendini serbest bırakmaz, içindekki parserları temizeler
		return ;
	clear_map(&data->plan); // önce tek tek harita satırlarını, sonra adres satırlarını, map=NULL,genişlikve yükselik 0
	clear_texture_path(&data->gfx.north);// config okurken olusturulan yol kpyalarını serbest bırak adresleri null
	clear_texture_path(&data->gfx.south);
	clear_texture_path(&data->gfx.west);
	clear_texture_path(&data->gfx.east);
	data->gfx.floor_color = -1;//renkleri başangıç değerlerine getir
	data->gfx.ceil_color = -1;
}