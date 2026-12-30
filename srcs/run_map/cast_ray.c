/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cast_ray.c                                         +:+      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkoc <alkoc@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:51:28 by alkoc             #+#    #+#             */
/*   Updated: 2026/12/02 00:51:28 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "../../Library/Libft/libft.h"
#include <math.h>

int	map_open(t_game *game, int x, int y)
{
	char	c;

	if (y < 0 || y >= game->rows || x < 0)
		return (0);
	if ((size_t)x >= ft_strlen(game->map->map_cont_arr[y]))
		return (0);
	c = game->map->map_cont_arr[y][x];
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static void	init_axis(t_axis *axis, double pos, double dir)
{
	axis->cell = (int)pos;
	axis->step = 1;
	axis->next = INFINITY;
	axis->delta = INFINITY;
	if (dir == 0.0)
		return ;
	axis->delta = fabs(1.0 / dir);
	axis->next = (axis->cell + 1 - pos) * axis->delta;
	if (dir < 0)
	{
		axis->step = -1;
		axis->next = (pos - axis->cell) * axis->delta;
	}
}

static double	advance(t_axis *axis)
{
	double	dist;

	dist = axis->next;
	axis->cell += axis->step;
	axis->next += axis->delta;
	return (dist);
}

double	cast_ray(t_game *game, int column, int *face)
{
	t_axis				x;
	t_axis				y;
	t_player_cord_info	*p;
	double				camera;
	double				dist;

	p = &game->map->player;
	camera = CAMERA_WIDTH * (2.0 * (column + 0.5) / VIEW_W - 1.0);
	init_axis(&x, p->x, p->dirx - p->diry * camera);
	init_axis(&y, p->y, p->diry + p->dirx * camera);
	while (1)
	{
		if (x.next < y.next)
		{
			dist = advance(&x);
			*face = (x.step < 0);
		}
		else
		{
			dist = advance(&y);
			*face = 2 + (y.step < 0);
		}
		if (!map_open(game, x.cell, y.cell))
			return (dist);
	}
}
