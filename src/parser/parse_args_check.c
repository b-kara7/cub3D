/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_check.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:36:50 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 17:35:09 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	has_cub_extension(char *filename)
{
	int	len;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len <= 4)
		return (0);
	if (filename[len - 5] == '/')
		return (0);
	if (ft_strncmp(filename + len - 4, ".cub", 4) != 0)
		return (0);
	return (1);
}

int	check_args(int argc, char **argv)
{
	if (argc != 2)
	{
		write(2, "Error\nYou need to give one map file.\n", 37);
		return (1);
	}
	if (!argv[1])
	{
		write(2, "Error\nMap file is missing.\n", 27);
		return (1);
	}
	if (!has_cub_extension(argv[1]))
	{
		write(2, "Error\nFile name has to end with .cub\n", 37);
		return (1);
	}
	return (0);
}
