/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_maps.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchams <mohchams@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 12:26:27 by mohchams          #+#    #+#             */
/*   Updated: 2025/03/24 09:41:54 by mohchams         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lib_solong.h"

static void	free_map_on_error(char **map, int i, char *line)
{
	while (i > 0)
		free(map[--i]);
	free(map);
	free(line);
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
		ft_printf("Error\n can't open carte : %s\n", filename);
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
		free(map);
		close(fd);
		return (NULL);
	}
	close(fd);
	return (map);
}
