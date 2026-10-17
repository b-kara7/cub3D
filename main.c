#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_project	data;
	int			ret;

	if (check_args(argc, argv))
		return (1);
	init_project(&data);
	ret = parse_file(&data, argv[1]);
	if (ret == 0)
	{
		printf("pos=(%.1f, %.1f) dir=(%.1f, %.1f) "
	"plane=(%.2f, %.2f)\n",
	data.actor.location_x, data.actor.location_y,
	data.actor.look_x, data.actor.look_y,
	data.actor.camera_plane_x, data.actor.camera_plane_y);
		/* Her şey geçerli, motoru başlatıyoruz! */
		start_game(&data);
	}
	else
		ret = 1;
	
	clear_graphics(&data);
	clear_parser(&data);
	return (ret);
}
