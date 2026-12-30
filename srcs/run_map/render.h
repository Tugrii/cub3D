/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           +:+      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkoc <alkoc@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:51:26 by alkoc             #+#    #+#             */
/*   Updated: 2026/12/02 00:53:25 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "../parser/parser.h"

# define VIEW_W 640
# define VIEW_H 480
# define CAMERA_WIDTH 0.66

typedef struct s_image
{
	void			*handle;
	unsigned char	*data;
	int				bits;
	int				stride;
	int				endian;
}	t_image;

typedef struct s_game
{
	t_map_all_infos	*map;
	void			*mlx;
	void			*win;
	t_image			img;
	int				rows;
	int				ceiling;
	int				floor;
	int				walls[4];
}	t_game;

typedef struct s_axis
{
	int		cell;
	int		step;
	double	next;
	double	delta;
}	t_axis;

int		run_map(t_map_all_infos *map);
int		draw_view(void *param);
int		key_press(int key, t_game *game);
int		map_open(t_game *game, int x, int y);
double	cast_ray(t_game *game, int column, int *face);
void	set_colors(t_game *game);

#endif
