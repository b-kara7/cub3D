/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:37:21 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 14:37:23 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	report_error(char *message)
{
	ft_putstr_fd("Error\n", 2);
	if (message)
		ft_putendl_fd(message, 2);
	return (1);
}
