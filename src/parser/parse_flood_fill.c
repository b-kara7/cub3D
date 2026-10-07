#include "cub3d.h"

static void	free_grid(char **grid)
{
	int	i;

	if (!grid)
		return ;
	i = 0;
	while (grid[i])
	{
		free(grid[i]);
		i++;
	}
	free(grid);
}

static char	**duplicate_grid(t_plan *plan)
{
	char	**copy;
	int		i;

	copy = calloc(plan->height + 1, sizeof(char *));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < plan->height)
	{
		copy[i] = ft_strdup(plan->map[i]);
		if (!copy[i])
		{
			free_grid(copy);
			return (NULL);
		}
		i++;
	}
	return (copy);
}

static int	is_within_bounds(t_plan *plan, int y, int x)
{
	return (y >= 0 && y < plan->height && x >= 0 && x < plan->width);
}

static int	flood_fill(char **grid, t_plan *plan, int y, int x)
{
	if (!is_within_bounds(plan, y, x))
		return (1);
	if (grid[y][x] == ' ')
		return (1);
	if (grid[y][x] == '1' || grid[y][x] == 'X')
		return (0);
	grid[y][x] = 'X';
	if (flood_fill(grid, plan, y + 1, x))
		return (1);
	if (flood_fill(grid, plan, y - 1, x))
		return (1);
	if (flood_fill(grid, plan, y, x + 1))
		return (1);
	if (flood_fill(grid, plan, y, x - 1))
		return (1);
	return (0);
}

int	check_map_closed(t_project *data)
{
	char	**grid;
	int		y;
	int		x;
	int		leak;

	if (find_player_pos(&data->plan, &y, &x))
		return (1);
	grid = duplicate_grid(&data->plan);
	if (!grid)
		return (report_error("Could not check map closure."));
	leak = flood_fill(grid, &data->plan, y, x);
	free_grid(grid);
	if (leak)
		return (report_error("Map is not closed."));
	return (0);
}