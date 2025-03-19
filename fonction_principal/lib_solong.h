/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lib_solong.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 19:13:49 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/19 15:15:52 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIB_SOLONG_H
# define LIB_SOLONG_H

# include "../external/get_next_line/get_next_line.h"
# include "../external/ft_printf/ft_printf.h"
# include "../external/libft/libft.h"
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

typedef struct s_exit
{
	int	prev_x;
	int	prev_y;
	int	old_x;
	int	old_y;
}t_exit;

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
	t_exit	exits;

}t_game;

typedef struct s_found
{
	int		p_count;
	int		c_count;
	int		e_count;
	int		c_found;
	int		e_found;
	int		width;
	int		height;

}t_found;

// INITIALISATION MAP (./maps/go_maps.c)

char	**load_map(char *filename);
void	print_map(char **map);
void	draw_map(t_game *game);
char	**copy_map(char **map);
// static char	**fill_map(int fd, char **map)

// INITIOALISATION ELEMENT (init_img.c)

void	load_img(t_game *game, int size);
void	*get_tile_image(t_game *game, char tile);
int		find_player_position(t_game *game);

// INITIALISATION WINDOWES (handle_cmd.c)

int		handle_key(int keycode, void *param);
int		handle_close(void *param);
void	game_mouv(t_game *game, int new_y, int new_x);

// PARSSING (parssing.c)

int		check_elements_and_size(t_game *game, t_found *found);
int		check_walls(t_game *game, int width, int height);
int		verif_condition_part1(t_found *found, t_game *game);
int		verif_condition_part2(t_found *found, t_game *game);
// static	int	check_char(t_game *game, t_found *found, int y, int x)

// PARSSING (parssing2.c)

void	verif_load_img(t_game *game);
void	flood_fill(char **map, t_found *found, int x, int y);
int		validate_map(t_game *game, t_found *found);
int		check_map_validity(t_game *game);
int		check_player_count(int p_count);

// FONCTIONS  (fonction_utils.c)

void	free_map_on_error(char **map, int i, char *line);
void	free_map(char **map_copy);
void	free_map_simple(char **map);
void	error(char *str);
void	cleanup_game(t_game *game);
void	victory_game(t_game *game);
int		no_valid_map(t_game *game);

// MAIN (nmain.c)

int		main(int ac, char **av);
// static void	init_found(t_found *found)
// static	int	init_game(t_game *game)
// static void	count_elements(t_game *game)

#endif