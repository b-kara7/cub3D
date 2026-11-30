/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: betul <betul@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:37:28 by bkara             #+#    #+#             */
/*   Updated: 2026/11/30 17:16:05 by betul            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "get_next_line.h"

static int	is_config_line(char *line)
{
	if (!line)
		return (0);
	while (*line == ' ' || *line == '\t')
		line++;
	if (config_matches(line, "NO") || config_matches(line, "SO"))
		return (1);
	if (config_matches(line, "WE") || config_matches(line, "EA"))
		return (1);
	if (config_matches(line, "F") || config_matches(line, "C"))
		return (1);
	return (0);
}

static int	is_empty_line(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] == '\0')
		return (1);
	return (line[i] == '\n' && line[i + 1] == '\0');
}

static int	handle_line(t_project *data, char *line, int *map_started)
{
	if (!data || !line || !map_started)
		return (report_error("Missing parser data."));
	if (is_empty_line(line))
	{
		if (*map_started == READ_MAP)
			*map_started = MAP_FINISHED;
		return (0);
	}
	if (*map_started == MAP_FINISHED)
		return (report_error("Unexpected content after the map."));
	if (is_config_line(line))
	{
		if (*map_started != READ_CONFIG)
			return (report_error("Config cannot appear after the map."));
		return (parse_config_line(data, line));
	}
	if (!is_map_row(line))
		return (report_error("Unknown config or invalid map character."));
	if (!config_complete(data))
		return (report_error("Config is incomplete before the map."));
	*map_started = READ_MAP;
	return (store_map_line(data, line));
}

static int	read_lines(t_project *data, int fd)
{
	char	*line;
	int		map_started;
	int		ret;

	map_started = READ_CONFIG;
	ret = get_next_line_status(fd, &line);
	while (ret == 1)
	{
		ret = handle_line(data, line, &map_started);
		free(line);
		if (ret != 0)
			return (get_next_line_reset(), ret);
		ret = get_next_line_status(fd, &line);
	}
	if (ret == -1)
		return (report_error("Could not read map file or allocate a line."));
	if (map_started == READ_CONFIG)
		return (report_error("Map is missing."));
	return (0);
}

int	parse_file(t_project *data, char *filename)
{
	int	fd;
	int	ret;

	if (!data || !filename)
		return (report_error("Missing project or filename."));
	get_next_line_reset();
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (report_error("Could not open map file."));
	ret = read_lines(data, fd);
	close(fd);
	if (ret)
		return (ret);
	if (pad_map(&data->plan))
		return (1);
	if (check_player_count(&data->plan))
		return (1);
	if (check_map_closed(data))
		return (1);
	if (check_step_plan(data))
		return (1);
	if (init_player(data))
		return (1);
	return (check_texture_files(data));
}