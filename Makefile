NAME		= cub3D
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I. -Ilibft -Ignl -Imlx
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
MLX_DIR		= mlx
MLX_LIB		= $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
HEADERS		= cub3d.h gnl/get_next_line.h

SRCS		= main.c \
			  src/parser/init_project.c \
			  src/parser/texture_start.c \
			  src/parser/parse_args_check.c \
			  src/parser/parse_colors.c \
			  src/parser/parse_config.c \
			  src/parser/parse_file.c \
			  src/parser/parse_file_utils_maps.c \
			  src/parser/parse_map_store.c \
			  src/parser/parse_clear.c \
			  src/parser/parse_error.c \
			  src/parser/parse_map_player.c \
			  src/parser/parse_map_closed.c \
			  src/parser/parse_mlx_setup.c \
			  src/parser/parse_mlx_clear.c \
			  src/parser/parse_textures.c \
			  gnl/get_next_line.c \
			  gnl/get_next_line_utils.c \
			  src/render/render.c \
			  src/render/background.c \
			  src/render/raycast.c \
			  src/render/dda.c \
			  src/render/draw_wall.c \
			  src/render/texture.c \
			  src/render/movement.c \
			  src/render/input.c \
			  src/parser/parse_step_plan.c \

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus