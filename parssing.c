/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 15:42:45 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/15 18:04:33 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static int	check_char(t_game *game, t_found *found, int y, int x)
{
	if (game->map[y][x] == 'P')
		found->p_count++;
	else if (game->map[y][x] == 'C')
		found->c_count++;
	else if (game->map[y][x] == 'E')
		found->e_count++;
	else if (game->map[y][x] != '0' && game->map[y][x] != '1')
		return (error("Caractère invalide dans la carte\n"), 0);
	return (1);
}

int	check_elements_and_size(t_game *game, t_found *found)
{
	int	y;
	int	x;

	y = 0;
	found->width = ft_strlen(game->map[0]);
	while (game->map[y])
	{
		if (ft_strlen(game->map[y]) != (size_t)found->width)
			return (error("La carte doit être rectangulaire\n"), 0);
		x = -1;
		while (game->map[y][++x])
			if (!check_char(game, found, y, x))
				return (0);
		y++;
	}
	found->height = y;
	return (1);
}

int	check_walls(t_game *game, int width, int height)
{
	int	x;
	int	y;

	if (!game || !game->map)
		return (0);
	x = 0;
	while (x < width)
	{
		if (game->map[0][x] != '1' || game->map[height - 1][x] != '1')
			return (ft_printf("Error\nLa carte doit être entourée de murs\n"),
				0);
		x++;
	}
	y = -1;
	while (++y < height)
		if (game->map[y][0] != '1' || game->map[y][width - 1] != '1')
			return (ft_printf("Error\nLa carte doit être entourée de murs\n"),
				0);
	return (1);
}

int	verif_condition_part1(t_found *found, t_game *game)
{
	if (!game || !found || !game->map || !game->map[0])
	{
		ft_printf("Error\nCarte vide\n");
		return (0);
	}
	if (!check_elements_and_size(game, found))
		return (0);
	if (found->p_count != 1)
		return (ft_printf("Error\nIl doit y avoir exactement 1 joueur (P)\n",
				0));
	return (1);
}

int	verif_condition_part2(t_found *found, t_game *game)
{
	if (!game || !found)
		return (0);
	if (found->c_count < 1)
	{
		ft_printf("Error\nIl doit y avoir au moins 1 collectible (C)\n");
		return (0);
	}
	if (found->e_count != 1)
	{
		ft_printf("Error\nIl doit y avoir exactement 1 sortie (E)\n");
		return (0);
	}
	if (!check_walls(game, found->width, found->height))
		return (0);
	return (1);
}
