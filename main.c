/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkara <bkara@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:38:59 by bkara             #+#    #+#             */
/*   Updated: 2026/11/28 14:39:06 by bkara            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_project	data;
	int			ret;

	if (check_args(argc, argv))
		return (1);
	init_project(&data);
	ret = parse_file(&data, argv[1]);
	if (ret == 0)
	{
		start_game(&data);
	}
	else
		ret = 1;
	
	clear_graphics(&data);
	clear_parser(&data);
	return (ret);
}
