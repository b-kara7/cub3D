#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_project	data;

	if (check_args(argc, argv))
		return (1);
	init_project(&data);
	if (parse_file(&data, argv[1]))
		return (1);
	return (0);
}