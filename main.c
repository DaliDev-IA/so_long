/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 19:12:18 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/15 18:08:21 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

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
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->tile_size = 32;
	game->win = mlx_new_window(game->mlx, 32 * found->width, 32 * found->height,
			"So Long");
	if (!game->win)
		return (0);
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
			x++;
		}
		y++;
	}
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_found	found;

	init_found(&found);
	if (argc != 2)
		return (error("Usage : ./so_long <fichier.ber>\n"), 1);
	game.map = load_map(argv[1]);
	if (!game.map || !validate_map(&game, &found))
	{
		if (game.map)
			free_map_simple(game.map);
		return (1);
	}
	if (!init_game(&game, &found))
		return (free_map(game.map), error("Chemin invalide : CA\n"), 1);
	load_images(&game);
	count_elements(&game);
	draw_map(&game);
	mlx_hook(game.win, 2, 1L << 0, handle_key, &game);
	mlx_hook(game.win, 17, 0, handle_close, &game);
	mlx_loop(game.mlx);
	return (0);
}
