/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_closed.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:37:43 by bkara             #+#    #+#             */
/*   Updated: 2026/12/01 16:57:22 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	cell_is_open(t_plan *plan, int y, int x)
{
	if (y == 0 || x == 0 || y == plan->height - 1
		|| x == plan->width - 1)
		return (1);
	if (plan->map[y - 1][x] == ' ' || plan->map[y + 1][x] == ' '
		|| plan->map[y][x - 1] == ' ' || plan->map[y][x + 1] == ' ')
		return (1);
	return (0);
}

int	check_map_closed(t_project *data)
{
	int	y;
	int	x;

	if (!data || !data->plan.map)
		return (report_error("Missing map for closure check."));
	y = 0;
	while (y < data->plan.height)
	{
		x = 0;
		while (x < data->plan.width)
		{
			if (ft_strchr("0NSEW", data->plan.map[y][x])
				&& cell_is_open(&data->plan, y, x))
				return (report_error("Map is not closed."));
			x++;
		}
		y++;
	}
	return (0);
}
