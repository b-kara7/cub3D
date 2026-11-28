/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_check.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:37:36 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 17:37:05 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	config_complete(t_project *data)
{
	if (!data)
		return (0);
	if (!data->gfx.north.file_path || !data->gfx.south.file_path)
		return (0);
	if (!data->gfx.west.file_path || !data->gfx.east.file_path)
		return (0);
	if (data->gfx.floor_color == -1 || data->gfx.ceil_color == -1)
		return (0);
	return (1);
}

int	is_map_row(char *line)
{
	int	i;
	int	has_content;

	if (!line)
		return (0);
	i = 0;
	has_content = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != ' ')
		{
			if (!ft_strchr("01NSEW", line[i]))
				return (0);
			has_content = 1;
		}
		i++;
	}
	if (line[i] == '\n' && line[i + 1] != '\0')
		return (0);
	return (has_content);
}
