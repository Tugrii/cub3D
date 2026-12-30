/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_view.c                                        +:+      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkoc <alkoc@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:51:29 by alkoc             #+#    #+#             */
/*   Updated: 2026/12/02 00:53:28 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "../../Library/mlx/mlx.h"

static int	rgb(int *channels)
{
	return (channels[0] << 16 | channels[1] << 8 | channels[2]);
}

void	set_colors(t_game *game)
{
	t_map_conf_info	*conf;

	conf = &game->map->map_conf;
	game->ceiling = mlx_get_color_value(game->mlx, rgb(conf->c_rgb_colors));
	game->floor = mlx_get_color_value(game->mlx, rgb(conf->f_rgb_colors));
	game->walls[0] = mlx_get_color_value(game->mlx, 0x976548);
	game->walls[1] = mlx_get_color_value(game->mlx, 0xB08059);
	game->walls[2] = mlx_get_color_value(game->mlx, 0x73818B);
	game->walls[3] = mlx_get_color_value(game->mlx, 0x51616D);
}

static void	put_pixel(t_image *img, int x, int y, unsigned int color)
{
	unsigned char	*dst;
	int				bytes;
	int				i;

	if (x < 0 || y < 0 || x >= VIEW_W || y >= VIEW_H)
		return ;
	bytes = img->bits / 8;
	dst = img->data + y * img->stride + x * bytes;
	i = 0;
	while (i < bytes)
	{
		if (img->endian)
			dst[bytes - i - 1] = color & 255;
		else
			dst[i] = color & 255;
		color >>= 8;
		i++;
	}
}

static void	draw_column(t_game *game, int x, double dist, int face)
{
	int	y;
	int	top;

	top = 0;
	if (dist > 1.0)
		top = (VIEW_H - (int)(VIEW_H / dist)) / 2;
	y = 0;
	while (y < VIEW_H)
	{
		if (y < top)
			put_pixel(&game->img, x, y, game->ceiling);
		else if (y >= VIEW_H - top)
			put_pixel(&game->img, x, y, game->floor);
		else
			put_pixel(&game->img, x, y, game->walls[face]);
		y++;
	}
}

int	draw_view(void *param)
{
	t_game	*game;
	int		x;
	int		face;
	double	dist;

	game = param;
	x = 0;
	while (x < VIEW_W)
	{
		dist = cast_ray(game, x, &face);
		draw_column(game, x, dist, face);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->img.handle, 0, 0);
	return (0);
}
