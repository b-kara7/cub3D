#include "cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	count_players_in_map(t_plan *plan)
{
	int	y;
	int	x;
	int	count;

	count = 0;
	y = 0;
	while (y < plan->height)
	{
		x = 0;
		while (plan->map[y][x])
		{
			if (is_player_char(plan->map[y][x]))
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

int	find_player_pos(t_plan *plan, int *y_out, int *x_out)
{
	int	y;
	int	x;

	y = 0;
	while (y < plan->height)
	{
		x = 0;
		while (plan->map[y][x])
		{
			if (is_player_char(plan->map[y][x]))
			{
				*y_out = y;
				*x_out = x;
				return (0);
			}
			x++;
		}
		y++;
	}
	return (report_error("Could not locate player on map."));
}

int	check_player_count(t_plan *plan)
{
	int	count;

	if (!plan || !plan->map)
		return (1);
	count = count_players_in_map(plan);
	if (count == 0)
		return (report_error("Map has no player start position."));
	if (count > 1)
		return (report_error("Map has more than one player start position."));
	return (0);
}