# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eelissal <eelissal@student.42lyon.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/22 09:55:14 by spunyapr          #+#    #+#              #
#    Updated: 2025/11/04 15:22:02 by eelissal         ###   ########lyon.fr    #
#                                                                              #
# **************************************************************************** #

# Compiler
CC = cc
CFLAGS = -Wall -Wextra -Werror -g3 -MMD -MP
MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11
INCLUDES = -Imlx -I$(INC_DIR)
INCLUDES_BONUS = -Imlx -I$(INC_BONUS_DIR)

# Directories
SRC_DIR = src
SRC_BONUS_DIR = src_bonus
INC_DIR = include
INC_BONUS_DIR = include_bonus
BUILD_DIR = build
BUILD_BONUS_DIR = build_bonus
LIB_DIR = libft
MLX_DIR = mlx

# Library name
LIBFT_NAME = libft.a
LIBFT = $(LIB_DIR)/$(LIBFT_NAME)
MLX_NAME = libmlx_Linux.a
MLX_LIB = $(MLX_DIR)/$(MLX_NAME)

NAME = cub3D
NAME_BONUS = cub3D_bonus

# Source files
SRCS := $(shell find $(SRC_DIR) -name "*.c")
SRCS_BONUS := $(shell find $(SRC_BONUS_DIR) -name "*.c")

# Header files
HEADERS := $(shell find $(INC_DIR) -name "*.h")
HEADERS_BONUS := $(shell find $(INC_BONUS_DIR) -name "*.h")

# Object files
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
OBJS_BONUS := $(patsubst $(SRC_BONUS_DIR)/%.c,$(BUILD_BONUS_DIR)/%.o,$(SRCS_BONUS))

# Dependency files
DEPS := $(OBJS:.o=.d)
DEPS_BONUS := $(OBJS_BONUS:.o=.d)

all: $(LIBFT) $(MLX_LIB) $(NAME)

-include $(DEPS)

# Build libft
$(LIBFT): FORCE
	make -C $(LIB_DIR)

# Build the mlx library
$(MLX_LIB):
	make -C $(MLX_DIR) all

# cub3D
$(NAME): $(OBJS) $(LIBFT) Makefile
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBFT) $(MLX_FLAGS) -lm

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

FORCE:

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(BUILD_BONUS_DIR)
	make -C $(LIB_DIR) clean
	make -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)
	make -C $(LIB_DIR) fclean

re: fclean all

bonus: $(LIBFT) $(MLX_LIB) $(NAME_BONUS)

-include $(DEPS_BONUS)

# cub3D bonus
$(NAME_BONUS): $(LIBFT) $(MLX_LIB) $(OBJS_BONUS)
	$(CC) $(CFLAGS) -o $@ $(OBJS_BONUS) $(LIBFT) $(MLX_FLAGS) -lm

$(BUILD_BONUS_DIR)/%.o: $(SRC_BONUS_DIR)/%.c | $(BUILD_BONUS_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -Imlx -I$(INC_BONUS_DIR) -c $< -o $@

$(BUILD_BONUS_DIR):
	mkdir -p $(BUILD_BONUS_DIR)

.PHONY: FORCE all clean fclean re
