/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_mapcont_list_to_array.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: <tgeler@stundent.42.istanbul.com.tr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:00:46 by tgeler            #+#    #+#             */
/*   Updated: 2026/11/30 03:20:55 by tgeler           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <stdlib.h>
#include "../error_msgs/error_msgs.h"

void	calc_how_many_lines_exist(t_map_cont_list *traversal, int *line_num)
{
	*line_num = 0;
	while (traversal)
	{
		(*line_num)++;
		traversal = traversal->next;
	}
}

void	copy_the_list_content_to_array(t_map_cont_list	*line, char *arr)
{
	int	i;

	i = 0;
	while (i < line->line_len)
	{
		arr[i] = line->line_content[i];
		i++;
	}
}

void	convert_mapcont_list_to_array(t_map_all_infos	*map_info)
{
	int				line_num;
	t_map_cont_list	*traversal;

	traversal = map_info->map_cont;
	calc_how_many_lines_exist(traversal, &line_num);
	map_info->map_cont_arr = malloc(sizeof(char *) * line_num);
	if (!(map_info->map_cont_arr))
		malloc_error(map_info);
	traversal = map_info->map_cont;
	line_num = 0;
	while (traversal)
	{
		map_info->map_cont_arr[line_num] = malloc(sizeof(char) * (traversal->line_len + 1));
		if (!(map_info->map_cont_arr[line_num]))
			malloc_error(map_info);
		map_info->map_cont_arr[line_num][traversal->line_len] = '\0';
		copy_the_list_content_to_array(traversal, map_info->map_cont_arr[line_num]);
		traversal->line_num = line_num;
		line_num++;
		traversal = traversal->next;
	}
}