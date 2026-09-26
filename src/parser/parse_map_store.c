#include "cub3d.h"

static int	add_map_row(t_plan *plan, char *row)
{
	char	**new_map;
	int		i;

	if ((size_t)plan->height + 2 > (size_t)-1 / sizeof(char *))
		return (1);
	new_map = malloc(sizeof(char *) * ((size_t)plan->height + 2));
	if (!new_map)
		return (1);
	i = 0;
	while (i < plan->height)
	{
		new_map[i] = plan->map[i];
		i++;
	}
	new_map[i] = row;
	new_map[i + 1] = NULL;
	free(plan->map);
	plan->map = new_map;
	plan->height++;
	return (0);
}