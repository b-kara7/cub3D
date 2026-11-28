/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_player.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:32:00 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 14:37:52 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

int	init_player(t_project *data)
{
	int		y;
	int		x;
	char	direction;

	if (!data || !data->plan.map)
		return (report_error("Missing player map data."));
	if (find_player_pos(&data->plan, &y, &x))
		return (1);
	direction = data->plan.map[y][x];
	data->actor.location_x = x + 0.5;
	data->actor.location_y = y + 0.5;
	set_player_direction(&data->actor, direction);
	return (0);
}
