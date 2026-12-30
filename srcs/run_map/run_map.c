/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_map.c                                          +:+      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkoc <alkoc@student.42istanbul.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:51:32 by alkoc             #+#    #+#             */
/*   Updated: 2026/12/02 00:56:07 by alkoc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "../../Library/mlx/mlx.h"
#include "../../Library/Libft/libft.h"
#include <stdlib.h>

static void	free_view(t_game *game)
{
	if (game->img.handle)
		mlx_destroy_image(game->mlx, game->img.handle);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

static int	open_view(t_game *game)
{
	t_image	*img;

	img = &game->img;
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx, VIEW_W, VIEW_H, "cub3D");
	if (!game->win)
		return (0);
	img->handle = mlx_new_image(game->mlx, VIEW_W, VIEW_H);
	if (!img->handle)
		return (0);
	img->data = (unsigned char *)mlx_get_data_addr(img->handle, &img->bits,
			&img->stride, &img->endian);
	return (img->data && img->bits >= 8 && img->bits <= 32
		&& img->bits % 8 == 0);
}

static int	close_view(t_game *game)
{
	return (mlx_loop_end(game->mlx));
}

static int	count_rows(t_map_cont_list *row)
{
	int	count;

	count = 0;
	while (row)
	{
		count++;
		row = row->next;
	}
	return (count);
}

int	run_map(t_map_all_infos *map)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	game.map = map;
	game.rows = count_rows(map->map_cont);
	if (!open_view(&game))
	{
		free_view(&game);
		ft_putendl_fd("Error\nCannot open game display", 2);
		return (1);
	}
	map->player.x += 0.5;
	map->player.y += 0.5;
	set_colors(&game);
	draw_view(&game);
	mlx_expose_hook(game.win, draw_view, &game);
	mlx_hook(game.win, 2, 1L << 0, key_press, &game);
	mlx_hook(game.win, 17, 0, close_view, &game);
	mlx_loop(game.mlx);
	free_view(&game);
	return (0);
}
