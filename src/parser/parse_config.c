/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:34:13 by bkara             #+#    #+#             */
/*   Updated: 2026/12/01 16:56:50 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	config_matches(char *line, char *name)
{
	size_t	len;

	if (!line || !name)
		return (0);
	len = ft_strlen(name);
	if (ft_strncmp(line, name, len) != 0)
		return (0);
	if (line[len] == ' ' || line[len] == '\t')
		return (1);
	if (line[len] == '\n' || line[len] == '\0')
		return (1);
	return (0);
}

static char	*cut_prefix(char *raw_line, int offset)
{
	char	*cut;

	if (!raw_line)
		return (NULL);
	if (offset < 0 || (size_t)offset > ft_strlen(raw_line))
		return (NULL);
	cut = ft_strtrim(raw_line + offset, " \t\n");
	return (cut);
}

static int	fill_texture(t_texture *side, char *raw_line, int offset)
{
	char	*path;

	if (!side)
		return (1);
	if (side->file_path)
		return (report_error("This wall texture is already set."));
	path = cut_prefix(raw_line, offset);
	if (!path)
		return (report_error("Could not read texture path."));
	if (path[0] == '\0')
	{
		free(path);
		return (report_error("Texture path is empty."));
	}
	side->file_path = path;
	return (0);
}

static int	fill_color(int *shade, char *raw_line, int offset)
{
	char	*value;
	int		fail;

	if (!shade)
		return (1);
	if (*shade != -1)
		return (report_error("This color is already set."));
	value = cut_prefix(raw_line, offset);
	if (!value)
		return (report_error("Could not read color value."));
	fail = parse_color_value(value, shade);
	free(value);
	return (fail);
}

int	parse_config_line(t_project *data, char *raw_line)
{
	if (!data || !raw_line)
		return (1);
	while (*raw_line == ' ' || *raw_line == '\t')
		raw_line++;
	if (config_matches(raw_line, "NO"))
		return (fill_texture(&data->gfx.north, raw_line, 2));
	if (config_matches(raw_line, "SO"))
		return (fill_texture(&data->gfx.south, raw_line, 2));
	if (config_matches(raw_line, "WE"))
		return (fill_texture(&data->gfx.west, raw_line, 2));
	if (config_matches(raw_line, "EA"))
		return (fill_texture(&data->gfx.east, raw_line, 2));
	if (config_matches(raw_line, "F"))
		return (fill_color(&data->gfx.floor_color, raw_line, 1));
	if (config_matches(raw_line, "C"))
		return (fill_color(&data->gfx.ceil_color, raw_line, 1));
	return (report_error("This line does not belong in the config."));
}
