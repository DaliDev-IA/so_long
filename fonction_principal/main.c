/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 19:12:18 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/19 15:12:41 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static void	init_exit(t_exit *exits)
{
	exits->prev_x = -1;
	exits->prev_y = -1;
	exits->old_x = 0;
	exits->old_y = 0;
}

static void	init_found(t_found *found)
{
	found->p_count = 0;
	found->c_count = 0;
	found->e_count = 0;
	found->c_found = 0;
	found->e_found = 0;
	found->width = 0;
	found->height = 0;
}

static int	init_game(t_game *game, t_found *found)
{
	int	tile_size;
	int	window_width;
	int	window_height;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (error("mlx_init a échoué"), 0);
	tile_size = 32;
	window_width = found->width * tile_size;
	window_height = found->height * tile_size;
	if (window_width > MAX_WINDOW_WIDTH || window_height > MAX_WINDOW_HEIGHT)
	{
		error("Map trop grande");
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		return (0);
	}
	game->tile_size = tile_size;
	game->win = mlx_new_window(game->mlx, window_width,
			window_height, "So Long");
	if (!game->win)
		return (error("mlx_new_window a échoué"), 0);
	game->moves = 0;
	game->collectibles = 0;
	return (1);
}

static void	count_elements(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'P')
			{
				game->player_x = x;
				game->player_y = y;
			}
			else if (game->map[y][x] == 'C')
				game->collectibles++;
			else if (game->map[y][x] == 'E')
				game->map[y][x] = '0';
			x++;
		}
		y++;
	}
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_found	found;
	t_exit	exits;
	char	*ext;

	init_exit(&exits);
	init_found(&found);
	if (argc != 2)
		return (error("Usage : ./so_long <fichier.ber>\n"), 1);
	ext = ft_strrchr(argv[1], '.');
	if (!ext || ft_strncmp(ext, ".ber", 5) != 0)
		return (error("le fichier doit avoir l'extension .ber\n"), 1);
	game.map = load_map(argv[1]);
	if (!game.map || !validate_map(&game, &found))
		no_valid_map(&game);
	if (!init_game(&game, &found))
		return (free_map(game.map), 1);
	verif_load_img(&game);
	count_elements(&game);
	draw_map(&game);
	mlx_hook(game.win, 2, 1L << 0, handle_key, &game);
	mlx_hook(game.win, 17, 0, handle_close, &game);
	mlx_loop(game.mlx);
	return (0);
}
