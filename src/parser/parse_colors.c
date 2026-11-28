/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:37:07 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 17:36:27 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_commas(char *value)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (value[i])
	{
		if (value[i] == ',')
			count++;
		i++;
	}
	return (count == 2);
}

static int	color_number(char *str)
{
	int	i;
	int	number;

	i = 0;
	number = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] < '0' || str[i] > '9')
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (number > 25 || (number == 25 && str[i] > '5'))
			return (-1);
		number = number * 10 + (str[i] - '0');
		i++;
	}
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] != '\0')
		return (-1);
	return (number);
}

static void	free_parts(char **parts)
{
	int	i;

	i = 0;
	while (parts[i])
	{
		free(parts[i]);
		i++;
	}
	free(parts);
}

static int	read_parts(char **parts, int *out)
{
	int	r;
	int	g;
	int	b;

	if (!parts[0] || !parts[1] || !parts[2] || parts[3])
		return (report_error("Color needs exactly 3 values."));
	r = color_number(parts[0]);
	g = color_number(parts[1]);
	b = color_number(parts[2]);
	if (r < 0 || g < 0 || b < 0)
		return (report_error("Color values must be numbers from 0 to 255."));
	*out = (r << 16) | (g << 8) | b;
	return (0);
}

int	parse_color_value(char *value, int *out)
{
	char	**parts;
	int		ret;

	if (!value || !out)
		return (report_error("Color data is missing."));
	if (!count_commas(value))
		return (report_error("Color needs exactly 2 commas."));
	parts = ft_split(value, ',');
	if (!parts)
		return (report_error("Could not allocate color values."));
	ret = read_parts(parts, out);
	free_parts(parts);
	return (ret);
}
