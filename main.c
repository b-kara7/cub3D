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
		// execute burada mlx_init / render_loop / mlx_loop çağıracak
	}
	clear_parser(&data);
	return (ret);
}