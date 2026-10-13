#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_project	data;
	int			ret;

	if (check_args(argc, argv))
		return (1);
	init_project(&data);
	ret = parse_file(&data, argv[1]);
	if (ret == 0 && validate_textures(&data) == 0)
	{
		/* Her şey geçerli, motoru başlatıyoruz! */
		start_game(&data);
	}
	else
		ret = 1;
	
	clear_parser(&data);
	return (ret);
}