/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save_player_info_at_start.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: <tgeler@stundent.42.istanbul.com.tr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 02:34:16 by tgeler            #+#    #+#             */
/*   Updated: 2026/11/30 03:21:25 by tgeler           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static	void	save_p_info(char dir, int x, int y, t_map_all_infos *map_info)
{
	map_info->player.x = x;
	map_info->player.y = y;
	if(dir == 'N')
	{
		map_info->player.dirx = 0.0;
		map_info->player.diry = -1.0;
	}
	else if(dir == 'S')
	{
		map_info->player.dirx = 0.0;
		map_info->player.diry = 1.0;
	}
	else if(dir == 'E')
	{
		map_info->player.dirx = 1.0;
		map_info->player.diry = 0.0;
	}
	else if(dir == 'W')
	{
		map_info->player.dirx = -1.0;
		map_info->player.diry = 0.0;
	}
}

void	save_player_info_at_start(t_map_all_infos *map_info)
{
	char			*direction_list;
	t_map_cont_list	*line;
	int				i;
	int				j;

	direction_list = "NSEW";
	line = map_info->map_cont;
	while (line)
	{
		i = 0;
		while (i < line->line_len)
		{
			j = 0;
			while (j < 4)
			{
				if (line->line_content[i] == direction_list[j])
					return (save_p_info(direction_list[j], i,
							line->line_num, map_info));
				j++;
			}
			i++;
		}
		line = line->next;
	}
	
}
