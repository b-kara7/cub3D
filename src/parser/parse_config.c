#include "cub3d.h"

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
	if (!ft_strncmp(raw_line, "NO ", 3))
		return (fill_texture(&data->gfx.north, raw_line, 3));
	if (!ft_strncmp(raw_line, "SO ", 3))
		return (fill_texture(&data->gfx.south, raw_line, 3));
	if (!ft_strncmp(raw_line, "WE ", 3))
		return (fill_texture(&data->gfx.west, raw_line, 3));
	if (!ft_strncmp(raw_line, "EA ", 3))
		return (fill_texture(&data->gfx.east, raw_line, 3));
	if (!ft_strncmp(raw_line, "F ", 2))
		return (fill_color(&data->gfx.floor_color, raw_line, 2));
	if (!ft_strncmp(raw_line, "C ", 2))
		return (fill_color(&data->gfx.ceil_color, raw_line, 2));
	return (report_error("This line does not belong in the config."));
}