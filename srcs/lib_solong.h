/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lib_solong.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:17:48 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/24 09:28:30 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIB_SOLONG_H
# define LIB_SOLONG_H

# include "./external/get_next_line/get_next_line.h"
# include "./external/ft_printf/ft_printf.h"
# include "./external/libft/libft.h"
# include <mlx.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307
# define ESC_KEY 53
# define MAX_WINDOW_WIDTH 1920
# define MAX_WINDOW_HEIGHT 1080

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	void	*img_wall;
	void	*img_floor;
	void	*img_collectible;
	void	*img_exit;
	void	*img_player;
	int		tile_size;
	int		player_x;
	int		player_y;
	int		moves;
	int		collectibles;
	int		exit_x;
	int		exit_y;
}	t_game;

typedef struct s_found
{
	int	p_count;
	int	c_count;
	int	e_count;
	int	c_found;
	int	e_found;
	int	width;
	int	height;
}	t_found;

// INITIALISATION MAP (./maps/go_maps.c)
		// load_map.c
char	**load_map(char *filename);

		// load_img.c
void	load_img(t_game *game, int size);
void	verif_load_img(t_game *game);
void	*get_tile_image(t_game *game, char tile);
void	draw_map(t_game *game);

		// mouv_player.c
int		handle_key(int keycode, void *param);
void	game_mouv(t_game *game, int new_y, int new_x);
int		find_player_position(t_game *game);

// PARSSING
		// parssing_1.c
void	flood_fill(char **map, t_found *found, int x, int y);
int		check_elements_and_size(t_game *game, t_found *found);
int		check_walls(t_game *game, int width, int height);
int		check_map_validity(t_game *game);

		// parssing_2.c
int		check_player_count(int p_count);
int		validate_map(t_game *game, t_found *found);
char	**copy_map(char **map);

		// parssing_3.c
int		check_elements_and_size(t_game *game, t_found *found);
int		check_walls(t_game *game, int width, int height);
int		verif_condition_part1(t_found *found, t_game *game);
int		verif_condition_part2(t_found *found, t_game *game);

// FONCTIONS_UTILS
		// fonctions_utils_1.c
void	error(char *str);
void	cleanup_game(t_game *game);
int		handle_close(void *param);
void	free_map(char **map);
int		no_valid_map(t_game *game);

		// fonctions_utils_2.c
void	victory_game(t_game *game);
void	print_map(char **map);
void	launch_game(t_game *game);

#endif