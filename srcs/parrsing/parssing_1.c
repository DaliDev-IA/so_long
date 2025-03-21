/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 12:23:13 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/21 17:46:01 by mohchams         ###   ########.fr       */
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
			return (error("La carte doit être entourée de murs"), 0);
		x++;
	}
	y = -1;
	while (++y < height)
		if (game->map[y][0] != '1' || game->map[y][width - 1] != '1')
			return (error("La carte doit être entourée de murs"), 0);
	return (1);
}

int	check_map_validity(t_game *game)
{
	if (!game || !game->map || !game->map[0])
		return (error("Carte invalide ou vide"), 0);
	return (1);
}
