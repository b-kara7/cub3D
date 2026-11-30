/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_step_plan.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: betul <betul@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:45:57 by bkara             #+#    #+#             */
/*   Updated: 2026/11/30 19:27:09 by betul            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"



static void	fill_step(t_plan *plan, char *seen, int y, int x)
{
	if (y < 0 || y >= plan->height || x < 0 || x >= plan->width)
		return ;
	if (seen[y * plan->width + x] || plan->map[y][x] == ' ')
		return ;
	seen[y * plan->width + x] = 1;
	fill_step(plan, seen, y - 1, x);
	fill_step(plan, seen, y + 1, x);
	fill_step(plan, seen, y, x - 1);
	fill_step(plan, seen, y, x + 1);
}

static void	set_walls(t_plan *plan, char *seen)
{
	int	y;
	int	x;

	y = 0;
	while (y < plan->height)
	{
		x = 0;
		while (x < plan->width)
		{
			if (plan->map[y][x] == '1')
				seen[y * plan->width + x] = 2;
			x++;
		}
		y++;
	}
}

static int	check_zero(t_plan *plan, char *seen, char *set)
{
	int	y;
	int	x;

	y = 0;
	while (y < plan->height)
	{
		x = 0;
		while (x < plan->width)
		{
			if (ft_strchr(set, plan->map[y][x])
				&& !seen[y * plan->width + x])
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

static int	free_and_error(char *buf, char *msg)
{
	free(buf);
	return (report_error(msg));
}
int	check_step_plan(t_project *data)
{
	char	*seen;
	size_t	cell_count;
	int		y;
	int		x;

	if (!data || !data->plan.map || find_player_pos(&data->plan, &y, &x))
		return (1);
	cell_count = (size_t)data->plan.height * data->plan.width;
	seen = malloc(cell_count);
	if (!seen)
		return (report_error("Could not allocate map check buffer."));
	ft_bzero(seen, cell_count);
	set_walls(&data->plan, seen);
	fill_step(&data->plan, seen, y, x);
	if (check_zero(&data->plan, seen, "0NSEW"))
		return (free_and_error(seen, "There is a separate map."));
	ft_bzero(seen, cell_count);
	fill_step(&data->plan, seen, y, x);
	if (check_zero(&data->plan, seen, "01NSEW"))
		return (free_and_error(seen, "Multiple maps are not allowed."));
	free(seen);
	return (0);
}