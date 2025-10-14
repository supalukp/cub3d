# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: spunyapr <spunyapr@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/22 09:55:14 by spunyapr          #+#    #+#              #
#    Updated: 2025/10/14 16:59:29 by spunyapr         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler
CC = cc
CFLAGS = -Wall -Wextra -Werror -g3 -MMD -MP
MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11
INCLUDES = -Imlx -I$(INC_DIR)

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
LIB_DIR = libft
MLX_DIR = mlx

# Library name
LIBFT_NAME = libft.a
LIBFT = $(LIB_DIR)/$(LIBFT_NAME)
MLX_NAME = libmlx_Linux.a
MLX_LIB = $(MLX_DIR)/$(MLX_NAME)

NAME = cub3D

# Source files
SRCS := $(shell find $(SRC_DIR) -name "*.c")
HEADERS := $(shell find $(INC_DIR) -name "*.h")

# Object files
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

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
	make -C $(LIB_DIR) clean
	make -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIB_DIR) fclean

re: fclean all

.PHONY: FORCE all clean fclean re
