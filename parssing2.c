/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 18:37:10 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/18 15:04:55 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

void	flood_fill(char **map, t_found *found, int x, int y)
{
	int	height;
	int	width;

	if (!map)
		return ;
	height = 0;
	while (map[height])
		height++;
	width = ft_strlen(map[0]);
	if (x < 0 || y < 0 || x >= width || y >= height)
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	if (map[y][x] == 'C')
		found->c_found++;
	if (map[y][x] == 'E')
		found->e_found++;
	map[y][x] = 'F';
	flood_fill(map, found, x + 1, y);
	flood_fill(map, found, x - 1, y);
	flood_fill(map, found, x, y + 1);
	flood_fill(map, found, x, y - 1);
}

void	load_img(t_game *game, int size)
{
	game->img_exit = mlx_xpm_file_to_image(game->mlx, "textures/exit.xpm",
			&size, &size);
	game->img_player = mlx_xpm_file_to_image(game->mlx, "textures/fantome.xpm",
			&size, &size);
	game->img_wall = mlx_xpm_file_to_image(game->mlx, "textures/mur_rouge.xpm",
			&size, &size);
	game->img_floor = mlx_xpm_file_to_image(game->mlx, "textures/sol.xpm",
			&size, &size);
	game->img_collectible = mlx_xpm_file_to_image(game->mlx,
			"textures/diamant.xpm", &size, &size);
}

int	validate_map(t_game *game, t_found *found)
{
	char	**map_copy;

	if (!game || !found || !verif_condition_part1(found, game))
		return (0);
	if (!verif_condition_part2(found, game))
		return (0);
	if (!find_player_position(game))
		return (0);
	map_copy = copy_map(game->map);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, found, game->player_x, game->player_y);
	if (found->c_found != found->c_count || found->e_found != 1)
	{
		error("Chemin invalide");
		free_map_simple(map_copy);
		return (0);
	}
	free_map_simple(map_copy);
	return (1);
}

int	check_map_validity(t_game *game)
{
	if (!game || !game->map || !game->map[0])
	{
		ft_printf("Error\nCarte invalide ou vide\n");
		return (0);
	}
	return (1);
}

int	check_player_count(int p_count)
{
	if (p_count != 1)
	{
		ft_printf("Error\nNombre de joueurs (P) invalide\n");
		return (0);
	}
	return (1);
}
