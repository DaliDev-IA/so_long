/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/15 16:16:05 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/15 16:43:39 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib_solong.h"
#include "lib_solong.h"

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

void	load_images(t_game *game)
{
	int	size;

	if (!game || !game->mlx)
	{
		ft_printf("Error\nInitialisation graphique invalide\n");
		exit(1);
	}
	size = game->tile_size;
	verif_load_images(game, size);
	if (!game->img_collectible)
		ft_printf("Error\nÉchec chargement textures/diamant.xpm (collectible)\n");
	game->img_exit = mlx_xpm_file_to_image(game->mlx, "textures/exit.xpm",
			&size, &size);
	if (!game->img_exit)
		ft_printf("Error\nÉchec chargement textures/exit.xpm(exit)\n");
	game->img_player = mlx_xpm_file_to_image(game->mlx, "textures/fantome.xpm",
			&size, &size);
	if (!game->img_player)
		ft_printf("Error\nÉchec chargement textures/fantome.xpm (joueur)\n");
	if (!game->img_wall || !game->img_floor || !game->img_collectible
		|| !game->img_exit || !game->img_player)
	{
		ft_printf("Error\nÉchec du chargement des images\n");
		exit(1);
	}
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
