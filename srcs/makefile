# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/22 12:12:38 by mohchams          #+#    #+#              #
#    Updated: 2025/03/22 17:41:20 by mohchams         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME = so_long
CC = cc
FLAGS = -Wall -Wextra -Werror -g3
CFLAGS = -Wall -Wextra -Werror -I./external/mini_libx -I. -I./external/get_next_line -g3

# FICHIERS SOURCES
SRCS = ./fonctions_utils/fonct_utils_1.c ./fonctions_utils/fonct_utils_2.c\
 ./init_map/load_img.c ./init_map/load_maps.c ./init_map/mouv_player.c\
 ./parssing/parssing_1.c ./parssing/parssing_2.c ./parssing/parssing_3.c main.c\
 
GNL_SRCS = ./external/get_next_line/get_next_line.c ./external/get_next_line/get_next_line_utils.c 

# CREATION DE FICHIERS OBJETS
GNL_OBJS = $(GNL_SRCS:.c=.o)
OBJS = $(SRCS:.c=.o) $(GNL_OBJS)

# BIBLIOTHEQUES
LIBFT = ./external/libft/libft.a
FT_PRINTF = ./external/ft_printf/libftprintf.a

MLX_DIR = ./external/mini_libx
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_INC = -I$(MLX_DIR)
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm # Retiré -lbsd

# COMPILATION PRINCIPALE
all: $(LIBFT) $(FT_PRINTF) $(MLX_LIB) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(FLAGS) $(OBJS) $(LIBFT) $(FT_PRINTF) $(MLX_FLAGS) -o $(NAME)

# COMPILATION DES FICHIERS .o
%.o: %.c lib_solong.h ./external/get_next_line/get_next_line.h
	$(CC) $(CFLAGS) $(MLX_INC) -c $< -o $@

# COMPILATION DES BIBLIOTHEQUES
$(LIBFT):
	$(MAKE) -C ./external/libft

$(FT_PRINTF):
	$(MAKE) -C ./external/ft_printf

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

# NETTOYAGE DES FICHIERS COMPILÉS
clean:
	rm -f $(OBJS)
	$(MAKE) -C ./external/libft clean
	$(MAKE) -C ./external/ft_printf clean
	$(MAKE) -C $(MLX_DIR) clean

# NETTOYAGE COMPLET
fclean: clean
	rm -f $(NAME)
	$(MAKE) -C ./external/libft fclean
	$(MAKE) -C ./external/ft_printf fclean
	rm -f $(MLX_LIB)

# RECOMPILE TOUT PROPREMENT
re: fclean all

.PHONY: all clean fclean re