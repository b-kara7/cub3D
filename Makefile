NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror -std=c99
CPPFLAGS = -I. -Iincludes -Ilibft -Ignl -Imlx

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

MLX_DIR = mlx
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRCS = main.c \
	src/parser/init_project.c \
	src/parser/texture_start.c \
	src/parser/parse_args_check.c \
	src/parser/parse_colors.c \
	src/parser/parse_config.c \
	src/parser/parse_file.c \
	src/parser/parse_map_check.c \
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


OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)
	
$(LIBFT): FORCE
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	$(RM) $(OBJS) $(DEPS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean
	$(MAKE) all

FORCE:

-include $(DEPS)

.PHONY: all clean fclean re FORCE
