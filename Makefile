# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: <tgeler@stundent.42.istanbul.com.tr>         +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 2026/09/01 09:08:14 by tgeler              #+#    #+#             #
#   Updated: 2026/11/30 03:19:13 by tgeler             ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

CC = cc

CFLAGS = -Wall -Wextra -Werror -g3

GNL_DIR = Library/get_next_line
GNL = $(GNL_DIR)/get_next_line.a

LIBFT_DIR = Library/Libft
LIBFT = $(LIBFT_DIR)/libft.a

MLX_DIR = Library/mlx
MLX = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz

SRCS = main.c\
		srcs/run_map/run_map.c\
		srcs/run_map/move_player.c\
		srcs/run_map/cast_ray.c\
		srcs/run_map/draw_view.c\
		srcs/check_map/check_config.c\
		srcs/check_map/check_file_extension.c\
		srcs/check_map/check_map_contain_valid_char.c\
		srcs/check_map/check_map_has_only_one_raydir.c\
		srcs/check_map/check_walls.c\
		srcs/check_map/check_map.c\
		srcs/error_msgs/general_error_mesages.c\
		srcs/error_msgs/malloc_errors.c\
		srcs/parser/convert_mapcont_list_to_array.c\
		srcs/parser/create_fd.c\
		srcs/parser/create_maps_linked_list.c\
		srcs/parser/free_map_info.c\
		srcs/parser/init_map_info.c\
		srcs/parser/make_line_format_suitable.c\
		srcs/parser/read_colors.c\
		srcs/parser/save_conf.c\
		srcs/parser/save_conf_utils.c\
		srcs/parser/split_maps_configuration_and_content.c\
		srcs/parser/save_player_info_at_start.c

OBJS = $(SRCS:.c=.o)

all: libft gnl mlx $(NAME)

libft:
	make -C $(LIBFT_DIR)

gnl:
	make -C $(GNL_DIR)

mlx:
	make -C $(MLX_DIR)

$(NAME): $(OBJS) $(LIBFT) $(GNL) $(MLX)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX_FLAGS) -o $(NAME)

%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean :
	rm -f $(OBJS)
	make clean -C $(LIBFT_DIR)
	make clean -C $(GNL_DIR)
	make clean -C $(MLX_DIR)

fclean: clean
	rm -f $(NAME)
	make fclean -C $(LIBFT_DIR)
	make fclean -C $(GNL_DIR)
	make fclean -C $(MLX_DIR)

re: fclean all

.PHONY: all clean fclean re libft gnl mlx
