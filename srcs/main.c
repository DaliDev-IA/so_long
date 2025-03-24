/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:14:48 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/24 09:38:01 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static void	init_game(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->map = NULL;
	game->img_wall = NULL;
	game->img_floor = NULL;
	game->img_collectible = NULL;
	game->img_exit = NULL;
	game->img_player = NULL;
	game->tile_size = 0;
	game->player_x = 0;
	game->player_y = 0;
	game->moves = 0;
	game->collectibles = 0;
	game->exit_x = -1;
	game->exit_y = -1;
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

static int	check_args_and_load(int argc, char **argv,
	t_game *game, t_found *found)
{
	char	*ext;

	if (argc != 2)
		return (error("Usage : ./so_long <fichier.ber>\n"), 1);
	ext = ft_strrchr(argv[1], '.');
	if (!ext || ft_strncmp(ext, ".ber", 5) != 0)
		return (error("le fichier doit avoir l'extension .ber"), 1);
	game->map = load_map(argv[1]);
	if (!game->map)
	{
		error("Erreur lors du chargement de la carte");
		no_valid_map(game);
		return (1);
	}
	if (!validate_map(game, found))
	{
		no_valid_map(game);
		return (1);
	}
	game->collectibles = found->c_count;
	return (0);
}

static int	init_graphics(t_game *game, t_found *found)
{
	game->tile_size = 32;
	if (found->width * game->tile_size > MAX_WINDOW_WIDTH
		|| found->height * game->tile_size > MAX_WINDOW_HEIGHT)
	{
		error("dimensions maximales (1920x1080)");
		no_valid_map(game);
		return (1);
	}
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		error("Erreur d'initialisation MLX");
		no_valid_map(game);
		return (1);
	}
	game->win = mlx_new_window(game->mlx, found->width * game->tile_size,
			found->height * game->tile_size, "So Long");
	if (!game->win)
	{
		free(game->mlx);
		error("Erreur de création de la fenêtre");
		no_valid_map(game);
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_found	found;

	init_game(&game);
	init_found(&found);
	if (check_args_and_load(argc, argv, &game, &found))
		return (1);
	if (init_graphics(&game, &found))
		return (1);
	launch_game(&game);
	return (0);
}
