/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/15 16:16:05 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/18 12:28:45 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib_solong.h"
#include "lib_solong.h"

static	void	clean_game(t_game *game)
{
	cleanup_game(game);
	exit(1);
}

void	*get_tile_image(t_game *game, char tile)
{
	void	*img;

	img = game->img_floor;
	if (tile == '1')
		img = game->img_wall;
	else if (tile == 'C')
		img = game->img_collectible;
	else if (tile == 'E')
		img = game->img_exit;
	else if (tile == 'P')
		img = game->img_player;
	return (img);
}

void	verif_load_img(t_game *game)
{
	int	size;

	if (!game || !game->mlx)
	{
		ft_printf("Error\nInitialisation graphique invalide\n");
		exit(1);
	}
	size = game->tile_size;
	ft_printf("Chargement des images avec tile_size = %d\n", size);
	load_img(game, size);
	if (!game->img_wall)
		error("Échec chargement (mur)");
	else if (!game->img_floor)
		error("Échec chargement (sol)");
	else if (!game->img_collectible)
		error("Échec chargement (collectible)");
	else if (!game->img_exit)
		error("Échec chargement (exit)");
	else if (!game->img_player)
		error("Échec chargement (joueur)");
	if (!game->img_wall || !game->img_floor || !game->img_collectible
		|| !game->img_exit || !game->img_player)
		clean_game(game);
}

int	find_player_position(t_game *game)
{
	int	y;
	int	x;
	int	p_count;

	if (check_map_validity(game) == 0)
		return (0);
	p_count = 0;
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
				p_count++;
			}
			x++;
		}
		y++;
	}
	return (check_player_count(p_count));
}
