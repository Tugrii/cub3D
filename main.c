/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: <tgeler@stundent.42.istanbul.com.tr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/02 09:55:20 by tgeler            #+#    #+#             */
/*   Updated: 2026/12/29 21:51:39 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "srcs/cub3d.h"
#include "srcs/run_map/render.h"

int	main(int argc, char **argv)
{
	int				fd;
	int				status;
	t_map_all_infos	*map_info;

	if (!check_map(argc, argv, &fd, &map_info))
		return (1);
	status = run_map(map_info);
	free_map_info(map_info);
	return (status);
}
