#include "cub3d.h"
#include <limits.h>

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
int	store_map_line(t_project *data, char *line)
{
	char	*row;
	size_t	len;

	if (!data || !line)
		return (report_error("Missing map data."));
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	if (len >= INT_MAX || data->plan.height >= INT_MAX - 1)
		return (report_error("Map is too large."));
	row = ft_substr(line, 0, len);
	if (!row)
		return (report_error("Could not copy map row."));
	if (add_map_row(&data->plan, row))
	{
		free(row);
		return (report_error("Could not extend map."));
	}
	if ((int)len > data->plan.width)
		data->plan.width = (int)len;
	return (0);
}