# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/22 19:13:34 by mohchams          #+#    #+#              #
#    Updated: 2025/03/15 16:57:47 by mohchams         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
CC = cc
FLAGS = -Wall -Wextra -Werror
CFLAGS = -Wall -Wextra -Werror -I./mini_libx -I. -I./get_next_line

# FICHIERS SOURCES
SRCS = main.c handle_cmd.c ./maps/go_map.c fonction_utils.c  parssing.c\
	parssing2.c init_img.c
GNL_SRCS = ./get_next_line/get_next_line.c ./get_next_line/get_next_line_utils.c 

# CREATION DE FICHIERS OBJETS
GNL_OBJS = $(GNL_SRCS:.c=.o)
OBJS = $(SRCS:.c=.o) $(GNL_OBJS)

# BIBLIOTHEQUES
LIBFT = ./libft/libft.a
FT_PRINTF = ./ft_printf/libftprintf.a

MLX_DIR = ./mini_libx
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_INC = -I$(MLX_DIR)
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm # Retiré -lbsd

# COMPILATION PRINCIPALE
all: $(LIBFT) $(FT_PRINTF) $(MLX_LIB) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(FLAGS) $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX_FLAGS) -o $(NAME)

# COMPILATION DES FICHIERS .o
%.o: %.c lib_solong.h ./get_next_line/get_next_line.h
	$(CC) $(CFLAGS) $(MLX_INC) -c $< -o $@

# COMPILATION DES BIBLIOTHEQUES
$(LIBFT):
	$(MAKE) -C libft

$(FT_PRINTF):
	$(MAKE) -C ft_printf

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

# NETTOYAGE DES FICHIERS COMPILÉS
clean:
	rm -f $(OBJS)
	$(MAKE) -C libft clean
	$(MAKE) -C ft_printf clean
	$(MAKE) -C $(MLX_DIR) clean

# NETTOYAGE COMPLET
fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean
	$(MAKE) -C ft_printf fclean
	rm -f $(MLX_LIB)

# RECOMPILE TOUT PROPREMENT
re: fclean all

.PHONY: all clean fclean re
