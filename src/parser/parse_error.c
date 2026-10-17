#include "cub3d.h"

int	report_error(char *message)
{
	ft_putstr_fd("Error\n", 2);
	if (message)
		ft_putendl_fd(message, 2);
	return (1);
}
