/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:49:03 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/21 19:49:18 by mohchams         ###   ########.fr       */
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

// int	main(int argc, char **argv)
// {
// 	t_game	game;
// 	t_found	found;
// 	char	*ext;

// 	init_found(&found);
// 	if (argc != 2)
// 		return (error("Usage : ./so_long <fichier.ber>\n"), 1);
// 	ext = ft_strrchr(argv[1], '.');
// 	if (!ext || ft_strncmp(ext, ".ber", 5) != 0)
// 		return (error("le fichier doit avoir l'extension .ber"), 1);
// 	game.map = load_map(argv[1]);
//     if (!game.map || !validate_map(&game, &found))
//     {
//         error("Erreur lors du chargement ou de la validation de la carte");
//         no_valid_map(&game);
//         return (1);
//     }
// 	draw_map(&game);
// 	mlx_hook(game.win, 2, 1L << 0, handle_key, &game);
// 	mlx_hook(game.win, 17, 0, handle_close, &game);
// 	mlx_loop(game.mlx);
// 	return (0);
// }


int main(int argc, char **argv)
{
    t_game  game;
    t_found found;
    char    *ext;

    init_found(&found);
    if (argc != 2)
        return (error("Usage : ./so_long <fichier.ber>\n"), 1);
    ext = ft_strrchr(argv[1], '.');
    if (!ext || ft_strncmp(ext, ".ber", 5) != 0)
        return (error("le fichier doit avoir l'extension .ber"), 1);
    game.map = load_map(argv[1]);
    if (!game.map)
    {
        error("Erreur lors du chargement de la carte");
        no_valid_map(&game);
        return (1);
    }
    if (!validate_map(&game, &found))
    {
        error("Carte invalide");
        no_valid_map(&game);
        return (1);
    }

    game.mlx = mlx_init();
    if (!game.mlx)
    {
        error("Erreur d'initialisation MLX");
        no_valid_map(&game);
        return (1);
    }
    game.tile_size = 32;
    game.win = mlx_new_window(game.mlx, found.width * game.tile_size, found.height * game.tile_size, "So Long");
    if (!game.win)
    {
        free(game.mlx);
        error("Erreur de création de la fenêtre");
        no_valid_map(&game);
        return (1);
    }

    draw_map(&game);
    mlx_hook(game.win, 2, 1L << 0, handle_key, &game);
    mlx_hook(game.win, 17, 0, handle_close, &game);
    mlx_loop(game.mlx);
    return (0);
}

 