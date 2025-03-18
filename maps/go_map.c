/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   go_map.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 17:18:30 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/17 18:14:36 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lib_solong.h"
#include "lib_solong.h"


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

static char	**fill_map(int fd, char **map)
{
	char	*line;
	int		i;
	int		len;

	i = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		len = ft_strlen(line);
		if (line[len - 1] == '\n')
			line[len - 1] = '\0';
		map[i] = ft_strdup(line);
		if (!map[i])
		{
			free_map_on_error(map, i, line);
			return (NULL);
		}
		free(line);
		i++;
		line = get_next_line(fd);
	}
	map[i] = NULL;
	return (map);
}

char	**load_map(char *filename)
{
	char	**map;
	int		fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_printf("Error\nImpossible d'ouvrir la carte : %s\n", filename);
		return (NULL);
	}
	map = malloc(sizeof(char *) * 100);
	if (!map)
	{
		close(fd);
		return (NULL);
	}
	map = fill_map(fd, map);
	if (!map)
	{
		close(fd);
		return (NULL);
	}
	close(fd);
	return (map);
}

void	print_map(char **map)
{
	int	y;

	y = 0;
	while (map[y])
	{
		printf("%s\n", map[y]);
		y++;
	}
}
