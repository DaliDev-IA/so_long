/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:32:43 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/22 15:58:26 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static void	remove_and_store_exit(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'E')
			{
				game->exit_x = x;
				game->exit_y = y;
				game->map[y][x] = '0';
				return ;
			}
			x++;
		}
		y++;
	}
}

int	check_player_count(int p_count)
{
	if (p_count != 1)
		return (error("Nombre de joueurs invalide"), 0);
	return (1);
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
	if (found->e_count != 1)
		return (error("une seule sortie autorise"), 0);
	map_copy = copy_map(game->map);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, found, game->player_x, game->player_y);
	if (found->c_found != found->c_count || found->e_found != 1)
	{
		error("Chemin invalide");
		free_map(map_copy);
		return (0);
	}
	free_map(map_copy);
	remove_and_store_exit(game);
	return (1);
}

char	**copy_map(char **map)
{
	int		y;
	int		i;
	char	**copy;

	y = 0;
	while (map[y])
		y++;
	copy = malloc(sizeof(char *) * (y + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < y)
	{
		copy[i] = ft_strdup(map[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[y] = NULL;
	return (copy);
}
