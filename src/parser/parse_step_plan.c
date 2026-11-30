/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_step_plan.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:45:57 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 20:25:00 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	fill_open_step(t_plan *plan, char *seen, int y, int x)
{
	if (y < 0 || y >= plan->height || x < 0 || x >= plan->width)
		return ;
	if (seen[y * plan->width + x] || !ft_strchr("0NSEW", plan->map[y][x]))
		return ;
	seen[y * plan->width + x] = 1;
	fill_open_step(plan, seen, y - 1, x);
	fill_open_step(plan, seen, y + 1, x);
	fill_open_step(plan, seen, y, x - 1);
	fill_open_step(plan, seen, y, x + 1);
}

static void	fill_plan_step(t_plan *plan, char *seen, int y, int x)
{
	if (y < 0 || y >= plan->height || x < 0 || x >= plan->width)
		return ;
	if (seen[y * plan->width + x] || plan->map[y][x] == ' ')
		return ;
	seen[y * plan->width + x] = 1;
	fill_plan_step(plan, seen, y - 1, x);
	fill_plan_step(plan, seen, y + 1, x);
	fill_plan_step(plan, seen, y, x - 1);
	fill_plan_step(plan, seen, y, x + 1);
}

static int	has_unseen_cell(t_plan *plan, char *seen, char *set)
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

int	check_step_plan(t_project *data)
{
	char	*seen;
	int		y;
	int		x;

	if (!data || !data->plan.map || find_player_pos(&data->plan, &y, &x))
		return (1);
	seen = malloc((size_t)data->plan.height * data->plan.width);
	if (!seen)
		return (report_error("Could not allocate map check buffer."));
	ft_bzero(seen, (size_t)data->plan.height * data->plan.width);
	fill_open_step(&data->plan, seen, y, x);
	if (has_unseen_cell(&data->plan, seen, "0NSEW"))
		return (free(seen), report_error("There is a separate map."));
	ft_bzero(seen, (size_t)data->plan.height * data->plan.width);
	fill_plan_step(&data->plan, seen, y, x);
	if (has_unseen_cell(&data->plan, seen, "01NSEW"))
		return (free(seen), report_error("Multiple maps are not allowed."));
	free(seen);
	return (0);
}
