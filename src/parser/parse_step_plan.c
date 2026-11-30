/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_step_plan.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: betul <betul@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:45:57 by bkara             #+#    #+#             */
/*   Updated: 2026/11/30 23:38:23 by betul            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	try_push(t_plan *plan, char *seen, int *stack, int pos)
{
	if (seen[pos] || plan->map[pos / plan->width][pos % plan->width] == ' ')
		return ;
	seen[pos] = 1;
	stack[++stack[0]] = pos;
}

static void	walk_connected(t_plan *plan, char *seen, int *stack, int start)
{
	int	cur;

	stack[0] = 1;
	stack[1] = start;
	seen[start] = 1;
	while (stack[0] > 0)
	{
		cur = stack[stack[0]--];
		if (cur / plan->width > 0)
			try_push(plan, seen, stack, cur - plan->width);
		if (cur / plan->width + 1 < plan->height)
			try_push(plan, seen, stack, cur + plan->width);
		if (cur % plan->width > 0)
			try_push(plan, seen, stack, cur - 1);
		if (cur % plan->width + 1 < plan->width)
			try_push(plan, seen, stack, cur + 1);
	}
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
	int		*stack;
	int		y;
	int		x;

	if (!data || !data->plan.map || find_player_pos(&data->plan, &y, &x))
		return (1);
	seen = malloc((size_t)data->plan.height * data->plan.width);
	stack = malloc(sizeof(int)
			* ((size_t)data->plan.height * data->plan.width + 1));
	if (!seen || !stack)
		return (free(seen), free(stack),
			report_error("Could not allocate map check buffer."));
	ft_bzero(seen, (size_t)data->plan.height * data->plan.width);
	walk_connected(&data->plan, seen, stack, y * data->plan.width + x);
	if (has_unseen_cell(&data->plan, seen, "01NSEW"))
		return (free(seen), free(stack),
			report_error("Multiple maps are not allowed."));
	return (free(seen), free(stack), 0);
}
