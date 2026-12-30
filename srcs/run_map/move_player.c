/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      +:+      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkoc <alkoc@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:51:31 by alkoc             #+#    #+#             */
/*   Updated: 2026/12/02 00:51:31 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "../../Library/mlx/mlx.h"
#include <X11/keysym.h>
#include <math.h>

static void	turn(t_player_cord_info *p, double angle)
{
	double	x;

	x = p->dirx;
	p->dirx = x * cos(angle) - p->diry * sin(angle);
	p->diry = x * sin(angle) + p->diry * cos(angle);
}

static void	move(t_game *game, double dx, double dy)
{
	t_player_cord_info	*p;
	double				x;
	double				y;

	p = &game->map->player;
	x = p->x + 0.12 * dx;
	y = p->y + 0.12 * dy;
	if (map_open(game, (int)floor(x), (int)floor(p->y)))
		p->x = x;
	if (map_open(game, (int)floor(p->x), (int)floor(y)))
		p->y = y;
}

int	key_press(int key, t_game *game)
{
	t_player_cord_info	*p;

	p = &game->map->player;
	if (key == XK_Escape)
		return (mlx_loop_end(game->mlx));
	else if (key == XK_Left)
		turn(p, -0.07);
	else if (key == XK_Right)
		turn(p, 0.07);
	else if (key == XK_w)
		move(game, p->dirx, p->diry);
	else if (key == XK_s)
		move(game, -p->dirx, -p->diry);
	else if (key == XK_a)
		move(game, p->diry, -p->dirx);
	else if (key == XK_d)
		move(game, -p->diry, p->dirx);
	else
		return (0);
	return (draw_view(game));
}
