/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:38:22 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 20:25:22 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	has_xpm_extension(char *path)
{
	int	len;

	if (!path)
		return (0);
	len = ft_strlen(path);
	if (len <= 4)
		return (0);
	if (path[len - 5] == '/')
		return (0);
	if (ft_strncmp(path + len - 4, ".xpm", 4) != 0)
		return (0);
	return (1);
}

static int	check_texture_path(char *path)
{
	int		fd;
	char	byte;
	ssize_t	count;

	if (!path || !*path)
		return (report_error("Texture path is missing."));
	if (!has_xpm_extension(path))
		return (report_error("Texture file has to end with .xpm"));
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (report_error("Could not open texture file."));
	count = read(fd, &byte, 1);
	close(fd);
	if (count != 1)
		return (report_error("Texture file is empty or unreadable."));
	return (0);
}

int	check_texture_files(t_project *data)
{
	if (!data)
		return (report_error("Missing texture data."));
	if (check_texture_path(data->gfx.north.file_path)
		|| check_texture_path(data->gfx.south.file_path)
		|| check_texture_path(data->gfx.west.file_path)
		|| check_texture_path(data->gfx.east.file_path))
		return (1);
	return (0);
}

static int	load_texture(void *mlx, t_texture *texture)
{
	texture->image = mlx_xpm_file_to_image(mlx, texture->file_path,
			&texture->width_x, &texture->height_y);
	if (!texture->image)
		return (report_error("Could not load XPM texture."));
	if (texture->width_x <= 0 || texture->height_y <= 0)
		return (report_error("Texture dimensions are invalid."));
	texture->pixel_data = mlx_get_data_addr(texture->image,
			&texture->pixel_bits, &texture->line_bytes, &texture->byte_order);
	if (!texture->pixel_data)
		return (report_error("Could not access texture pixels."));
	return (0);
}

int	validate_textures(t_project *data)
{
	if (!data || !data->gfx.mlx)
		return (report_error("MLX is missing for texture loading."));
	if (load_texture(data->gfx.mlx, &data->gfx.north)
		|| load_texture(data->gfx.mlx, &data->gfx.south)
		|| load_texture(data->gfx.mlx, &data->gfx.west)
		|| load_texture(data->gfx.mlx, &data->gfx.east))
		return (1);
	return (0);
}
