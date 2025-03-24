/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:26:05 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/22 13:53:51 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

void	load_img(t_game *game, int size)
{
	game->img_exit = mlx_xpm_file_to_image(game->mlx, "textures/exit.xpm",
			&size, &size);
	game->img_player = mlx_xpm_file_to_image(game->mlx,
			"textures/fantome.xpm",
			&size, &size);
	game->img_wall = mlx_xpm_file_to_image(game->mlx,
			"textures/mur_rouge.xpm",
			&size, &size);
	game->img_floor = mlx_xpm_file_to_image(game->mlx, "textures/sol.xpm",
			&size, &size);
	game->img_collectible = mlx_xpm_file_to_image(game->mlx,
			"textures/diamant.xpm", &size, &size);
}

void	verif_load_img(t_game *game)
{
	int	size;

	if (!game || !game->mlx)
		error("Initialisation graphique invalide");
	else
	{
		size = game->tile_size;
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
	}
	if (!game->img_wall || !game->img_floor || !game->img_collectible
		|| !game->img_exit || !game->img_player || !game || !game->mlx)
	{
		cleanup_game(game);
		exit(1);
	}
}

void	*get_tile_image(t_game *game, char tile)
{
	void	*img;

	img = NULL;
	if (tile == '0')
		img = game->img_floor;
	if (tile == '1')
		img = game->img_wall;
	else if (tile == 'C')
		img = game->img_collectible;
	else if (tile == 'E')
		img = game->img_exit;
	else if (tile == 'P')
		img = game->img_player;
	if (!img)
		return (NULL);
	return (img);
}

void	draw_map(t_game *game)
{
	int		x;
	int		y;
	void	*img;

	if (!game || !game->mlx || !game->win || !game->map)
		return ;
	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			img = get_tile_image(game, game->map[y][x]);
			if (!img)
			{
				ft_printf("Image manquante %c'\n", game->map[y][x]);
				return ;
			}
			mlx_put_image_to_window(game->mlx,
				game->win, img, x * game->tile_size,
				y * game->tile_size);
			x++;
		}
		y++;
	}
}
