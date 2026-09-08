#include "cub3d.h"

static int	is_config_line(char *line)
{
	if (!ft_strncmp(line, "NO ", 3) || !ft_strncmp(line, "SO ", 3))
		return (1);
	if (!ft_strncmp(line, "WE ", 3) || !ft_strncmp(line, "EA ", 3))
		return (1);
	if (!ft_strncmp(line, "F ", 2) || !ft_strncmp(line, "C ", 2))
		return (1);
	return (0);
}

static int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (line[i] == '\n' || line[i] == '\0');
}

static int	handle_line(t_project *data, char *line, int *map_started)
{
	if (*map_started == 0 && is_empty_line(line))
		return (0);
	if (*map_started == 0 && is_config_line(line))
		return (parse_config_line(data, line));
	*map_started = 1;
	return (store_map_line(data, line));
}

int	parse_file(t_project *data, char *filename)
{
	int		fd;
	char	*line;
	int		map_started;
	int		ret;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		write(2, "Error\nCould not open map file.\n", 32);
		return (1);
	}
	map_started = 0;
	ret = 0;
	line = get_next_line(fd);
	while (line && ret == 0)
	{
		ret = handle_line(data, line, &map_started);
		free(line);
		line = get_next_line(fd);
	}
	if (line)
		free(line);
	close(fd);
	return (ret);
}